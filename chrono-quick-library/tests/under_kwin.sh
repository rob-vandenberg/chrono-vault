#!/bin/bash
# --- Version ------------------------------------------------------------
# under_kwin.sh 0.0.22
# --- Version history ----------------------------------------------------
# v0.0.22: Tests at the same moment no longer share one X server: the server itself says whether a number is free
# v0.0.11: Taken over from the library made with Qt Widgets; WINDOW_MANAGER is the process of the window manager on X11
#
# under_kwin.sh x11|bare|wayland <program> [arguments]: runs the program on a closed screen of its own with a real KWin, never on the desktop.
# "bare" is the X server without a window manager: the program plays it.
# Wayland: KWin on a virtual screen. X11: an X server inside that, with the X11 KWin as its window manager. 77: KWin isn't here.
set -u
kind=$1
shift
for each in kwin_wayland dbus-run-session $([ "$kind" = x11 ] && echo kwin_x11) $([ "$kind" != wayland ] && echo Xwayland xprop) $([ "$kind" = bare ] && echo xwininfo); do
    command -v "$each" > /dev/null || { echo "$each is not installed"; exit 77; }
done
work=$(mktemp -d)
# A service of the desktop can have a folder mounted in there.
trap 'mountpoint -q "$work/run/doc" && fusermount3 -u "$work/run/doc"; rm -rf "$work"' EXIT
mkdir -p "$work/home/.config" "$work/run"
chmod 700 "$work/run"
# The title bar has a larger font than the programs, as on many desktops: a title must fit in that one.
printf '[WM]\nactiveFont=Noto Sans,12,-1,5,400,0,0,0,0,0,0,0,0,0,0,1\n' > "$work/home/.config/kdeglobals"
# The program writes to 5: what the desktop's services write, and how long they stay, is not this test's.
cat > "$work/inner.sh" <<'INNER'
until_there() { for _ in $(seq 100); do [ -e "$1" ] && return; sleep 0.1; done; { echo "$1 did not come"; cat "$WORK"/*.log; } >&5; exit 1; }
until_kwin() { for _ in $(seq 100); do gdbus call --session -d org.kde.KWin -o /Scripting -m org.freedesktop.DBus.Peer.Ping > /dev/null 2>&1 && return; sleep 0.1; done; }
if [ "${IN_X11:-}" = yes ] && [ "$KIND" = bare ]; then
    # Known before the program starts, as with a real one.
    root=$(xwininfo -root | grep -o '0x[0-9a-f]*' | head -1)
    xprop -root -f _NET_SUPPORTING_WM_CHECK 32x -set _NET_SUPPORTING_WM_CHECK "$root"
    xprop -root -f _NET_SUPPORTED 32a -set _NET_SUPPORTED _NET_FRAME_EXTENTS
    "$@" >&5 2>&1 5>&-
    exit $?
fi
if [ "${IN_X11:-}" = yes ]; then
    env -u KWIN_COMPOSE kwin_x11 --no-kactivities > "$WORK/x11.log" 2>&1 &
    manager=$!
    export WINDOW_MANAGER=$manager
    until_kwin
    "$@" >&5 2>&1 5>&-
    result=$?
    kill $manager
    exit $result
fi
kwin_wayland --virtual --no-lockscreen --width 1920 --height 1080 -s chrono-test > "$WORK/wayland.log" 2>&1 &
screen=$!
until_there "$XDG_RUNTIME_DIR/chrono-test"
if [ "$KIND" != wayland ]; then
    # A number that no desktop uses. Another test can choose the same one at this moment, so it only counts when the server that is started here
    # has it: the server puts its process in the lock of the number, and ends when another one was first. Then the next number is tried.
    display=77
    while true; do
        while [ -e /tmp/.X11-unix/X$display ] || [ -e /tmp/.X$display-lock ]; do display=$((display + 1)); done
        WAYLAND_DISPLAY=chrono-test Xwayland :$display -geometry 1920x1080 -ac -noreset > "$WORK/server.log" 2>&1 &
        server=$!
        for _ in $(seq 100); do
            [ -e /tmp/.X11-unix/X$display ] && [ "$(tr -d ' ' 2> /dev/null < /tmp/.X$display-lock)" = $server ] && break 2
            kill -0 $server 2> /dev/null || break
            sleep 0.1
        done
        grep -q 'already active' "$WORK/server.log" && continue
        { echo "the X server did not come"; cat "$WORK"/*.log; } >&5
        kill $server $screen 2> /dev/null
        exit 1
    done
    # A bus of its own: the other KWin has the name on the first one.
    IN_X11=yes DISPLAY=:$display QT_QPA_PLATFORM=xcb dbus-run-session bash "$WORK/inner.sh" "$@"
    result=$?
    kill $server
else
    until_kwin
    WAYLAND_DISPLAY=chrono-test QT_QPA_PLATFORM=wayland "$@" >&5 2>&1 5>&-
    result=$?
fi
kill $screen
exit $result
INNER
env -i HOME="$work/home" XDG_RUNTIME_DIR="$work/run" PATH="$PATH" LANG=C.UTF-8 XDG_CURRENT_DESKTOP=KDE KDE_FULL_SESSION=true KDE_SESSION_VERSION=6 KIND="$kind" WORK="$work" PICTURES="${PICTURES:-}" \
    KWIN_WAYLAND_NO_PERMISSION_CHECKS=1 KWIN_SCREENSHOT_NO_PERMISSION_CHECKS=1 KWIN_COMPOSE="${KWIN_COMPOSE:-Q}" \
    dbus-run-session bash "$work/inner.sh" "$@" 5>&1 > "$work/services.log" 2>&1
