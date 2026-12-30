# Reading websites

`CWebReader`, in `src/chrono_quick/web/`, reads a page or a file from the web, from C++ and from QML. It works in the background: no window waits for it. Each request says how it is read:

1. **`CWeb.QtNetwork`**: with Qt's own network, as every Qt program does it. Every program has it.
2. **`CWeb.Browser`**: as a browser. [curl-impersonate](https://github.com/lexiforest/curl-impersonate) says on the connection what the chosen browser says: the first message of the secure connection, the HTTP version and its settings, and the headers in their order. A program has it only when it [switches it on](#switching-the-method-browser-on).

Both are asked in the same way, and answer in the same way.

## In QML

```qml
CWebReader {
    id: reader
    timeLimit: 20000
}
CButton {
    text: qsTr("Read")
    onClicked: {
        const transfer = reader.read("https://example.org/", {method: CWeb.Browser})
        transfer.finished.connect(answer => {
            if (answer.problem !== CWeb.NoProblem)
                message.text = answer.problemText
            else if (answer.status === 200)
                message.text = answer.text
        })
    }
}
```

`read(address, options)` takes these options. What isn't given is what the reader has.

| Option | What | Without it |
|---|---|---|
| `method` | `CWeb.QtNetwork` or `CWeb.Browser` | that of the reader; there `CWeb.QtNetwork` |
| `profile` | The browser, by its `name` in `profiles` | that of the reader; there the newest Chrome for Windows |
| `verb` | `"GET"`, `"POST"`, `"PUT"`, `"HEAD"` and so on | `"GET"` |
| `body`, `contentType` | What is sent (a text goes as UTF-8), and what it is | nothing |
| `headers` | `{"Accept-Language": "nl"}`: each stands in the place of the usual one. An empty text takes the usual one away; Qt keeps a few of its own | none |
| `file` | The full path of the file that gets the answer | the answer stays in memory |
| `keepsCookies` | `false`: no cookie comes from an earlier request or goes to a later one | `true` |
| `redirectLimit` | How often a site may send on to another address; 0: the redirect is the answer | 10 |
| `timeLimit` | Milliseconds for the whole request; 0: no limit | 0 |
| `silenceLimit` | Milliseconds in which nothing comes or goes; 0: no limit. A request that waits for others to the same site isn't silent while those move | 30,000 |
| `memoryLimit` | The largest answer in memory, in bytes, after it is opened; 0: no limit | 32 MB |

`method`, `profile`, `keepsCookies` and the four limits are properties of the reader too, for all its requests.

`read()` gives a `CWebTransfer`: `progress` (0 to 1; -1 while the size isn't known), `received`, `total`, `stop()`, and `finished(answer)`, which always comes, once. After that the transfer is gone, so keep nothing of it but the answer.

## In C++

```cpp
#include "chrono_quick/web/c_web_reader.h"

auto* reader = new CWebReader(this);
WebRequest request = reader->request(QUrl("https://example.org/data"));
request.method = CWeb::Method::Browser;
request.verb = "POST";
request.body = R"({"a": 1})";
request.contentType = "application/json";
connect(reader->read(request), &CWebTransfer::finished, this, [](const WebAnswer& answer) {
    if (answer.problem == CWeb::Problem::NoProblem && answer.status == 200)
        use(answer.bytes);
});
```

`CWebReader` is used from the thread it was made in. In a test, `QSignalSpy` waits for `finished`.

## The answer

| | |
|---|---|
| `problem`, `problemText` | Why there is no answer, and a sentence for the user in the language of the program |
| `status` | The number the site answered with. **403, 404 or 500 is an answer, and no problem**: the program looks at it itself |
| `address` | The last address, after every redirect |
| `headers`, `header(name)`, `headerValues(name)` | The headers of the last answer |
| `bytes` | The answer, opened when it was compressed |
| `text` | The same as text, in the encoding that the headers or the page name; without one UTF-8, or else that of Western Europe |
| `file` | The file that was written |

The problems, all in `CWeb`:

| Name | When |
|---|---|
| `NoProblem` | There is an answer |
| `BadAddress` | Not an address of the web (`http` or `https`), or the site sent on to one that isn't |
| `BadRequest` | A method or a header that can't be sent, such as one with a new line in it |
| `NameNotFound` | Nobody knows the name of the site, or there is no network |
| `NoConnection` | The site can't be reached, no secure connection can be made, or the proxy refuses, such as for a wrong password |
| `CertificateRefused` | The site can't prove who it is |
| `TimeOver` | One of the two time limits |
| `BrokenOff` | The connection ended before the answer was complete; [a few cases](#what-it-cant-notice) can't be noticed |
| `TooManyRedirects`, `TooLarge` | More than the limit |
| `FileNotWritten` | The file can't be written, or the disk is full |
| `Stopped` | `stop()` |
| `UnknownProfile` | A browser that isn't in `profiles` |
| `NotInThisBuild` | The method Browser in a program that doesn't have it |

## What it does by itself

1. **Certificates** are always checked, against those of the system. On Linux the method Browser looks for their file when the program runs, because every distribution has it in another place; on Windows it takes those of Windows. No switch turns the check off.
2. **A file** gets its name only when it is whole. Until then the old file of that name stays as it is. Of a few answers nobody can tell whether they are whole: see [What it can't notice](#what-it-cant-notice). Only an answer with a status of 200 to 299 goes into the file; the page that comes with a 404 is in `bytes`.
3. **Cookies** belong to one reader, and each method has its own. They are in memory, and gone with the reader. `forgetCookies()` empties both. A header `Cookie` that the program gives goes along with the kept ones; with `keepsCookies: false` it goes alone.
4. **Redirects** are followed as a browser does, also from `https` to `http`. After 301, 302 and 303 what was sent isn't sent again; after 307 and 308 it is. A header `Authorization` or `Cookie` that the program gave doesn't go along to another site.
5. **A proxy** is the one of the program, for both methods: `QNetworkProxy::setApplicationProxy()`, or `QNetworkProxyFactory::setUseSystemConfiguration(true)` for that of the system. Without it there is none.
6. **Names of sites** are asked for by the system with Qt. The method Browser asks the name servers that the system has set, itself. So where a firewall lets only known programs out, the program must be let out, or a request ends with `TimeOver`; a name that only the system can find, such as one that ends in `.local`, is for `CWeb.QtNetwork`.
7. **A reader that goes away** stops its requests, and `finished` doesn't come any more. Closing the program doesn't wait for a site or a name server.

## What it can't notice

An answer that is shorter than the size the site announced is always `BrokenOff`. These are the cases where the announced size doesn't help:

1. **An answer in chunks over plain `http`, with `CWeb.QtNetwork`.** It has no announced size. When it breaks off, Qt says so, except when its first part is already there at the moment the request has just been sent: then Qt can call it whole, and gives no sign by which it can be told from a whole one. In a trial with a server on the same computer that was 3 of 18,748 broken answers. It was not seen over `https` (0 of 4,152), nor with `CWeb.Browser`. A program that must know reads over `https`, or compares the file with a size or a checksum that it knows.
2. **An answer without a size and not in chunks**, with both methods. There the end of the connection is the end of the answer, so nobody can tell a broken one from a whole one.
3. **A compressed answer with nothing in it, with `CWeb.QtNetwork`.** This is the other way around: a whole one can be `BrokenOff`, when its 20 bytes come in several tiny pieces at almost the same moment, because Qt doesn't tell the size of each. From an ordinary web server they come in one piece, and it is read as it should.

## What it does not do

It runs no scripts and shows no page. It has no HTTP/3 of its own choice, no WebSocket and no login window. The method Browser imitates a browser's connection and headers, nothing that happens in a page.

## The browsers

`CWebReader.profiles` lists every browser of the fetched version, the newest of each first, with `name`, `text`, `browser`, `version` and `system`. A dropdown for the settings of a program:

```qml
CDropDown {
    model: reader.profiles
    textRole: "text"
    valueRole: "name"
    Component.onCompleted: currentIndex = indexOfValue(reader.profile || reader.defaultProfile)
    onActivated: reader.profile = currentValue
}
```

Without a choice it is `defaultProfile`, the newest Chrome for Windows: `chrome152` in curl-impersonate 2.5.0. Keep the `name` in the settings. A kept name that a later version no longer has gives `UnknownProfile`: look in `profiles` whether it is still there, and leave `profile` empty when it isn't.

**The class adds nothing to the browser.** No header, no name, no cipher and no HTTP version of its own goes on the connection; what the program gives goes over what the browser has. Where curl would add something that a browser doesn't say (`Expect` with a large body, a `Content-Type` that nobody gave), that is taken away.

The profile `okhttp4_android` is marked as not working by the makers of curl-impersonate 2.5.0: it has the headers of Safari.

## Switching the method Browser on

One line in the program's `CMakeLists.txt`, before `add_subdirectory(chrono-quick-library)`:

```cmake
set(CHRONO_QUICK_WEB_BROWSER ON)
```

CMake then fetches the official file of curl-impersonate for Linux or Windows (x86_64) from its release on GitHub, and checks its SHA-256. It stays in the folder of the build. With `-DFETCHCONTENT_SOURCE_DIR_CURL_IMPERSONATE=<folder>` it is taken from a folder with the unpacked file, and nothing is fetched. The build puts `libcurl-impersonate.so.4` (5.3 MB) or `libcurl-impersonate.dll` (4.1 MB) beside every program of the build that has this library.

Without the line nothing is fetched, no package gets larger, `hasBrowser` is `false`, `profiles` is empty, and the method Browser gives `NotInThisBuild`. The same is so on another processor, and when the file isn't there.

### In the package

The file and the licenses of everything in it go into the package. In the program's `CMakeLists.txt`, after `add_subdirectory(chrono-quick-library)`:

```cmake
install(TARGETS chrono-example DESTINATION .)
chrono_quick_install_web_browser(DESTINATION lib LICENSES licences/curl-impersonate)
```

`cmake --install` puts them there. Without the method Browser the line does nothing, so it can always stand there. The file may be in the folder of the program file, in `lib` in that folder, or in `lib` beside that folder; on Windows use `DESTINATION .`. It is looked for nowhere else.

For a `.deb` or `.rpm` made with nfpm from the folder that `cmake --install` filled, nothing more is needed:

```yaml
contents:
  - src: build-release/chrono-example
    dst: /opt/chrono-example
    type: tree
overrides:
  deb:
    depends:
      - ca-certificates
  rpm:
    depends:
      - ca-certificates
```

and in `packaging/extend/package-check.sh` a look whether `lib/libcurl-impersonate.so.4` and `licences/curl-impersonate/LICENSE_CURL` are in the package. The file needs GLIBC 2.17 and nothing else. For Inno Setup the folder that `cmake --install` filled holds everything too.

**The license.** curl-impersonate has the MIT license; the parts in it have their own. The Linux file has libidn2 in it, which is under the LGPL. So it stays a file of its own, which the user can replace, and is never linked into the program.

## Why it is loaded and not linked

The Linux file has BoringSSL, zlib, zstd, nghttp2 and others in it, and shows about 1,700 names of them to everybody. Qt has OpenSSL, and the program or the desktop often has zlib or another curl. In one program the first one with a name answers for all. Tried on Linux: loaded in the ordinary way beside the libraries of the system, more than 200 of its own calls were answered by the wrong library.

So `WebBrowserLibrary` loads it when it is first needed, with `RTLD_LOCAL` (nobody else sees its names) and `RTLD_DEEPBIND` (it takes its own names before all others). On Windows a file always says from which file it takes a name, so nothing can mix there. `tests/test_web_browser.cpp` looks at every one of those names, and reads over `https` with Qt and as a browser in one program, in both orders.

**Never link `libcurl-impersonate` in a program**, also not for something that this class doesn't do.

## Going to a newer curl-impersonate

1. `cmake/web_browser.cmake`: the version, and the SHA-256 of the two files, from the page of the release on GitHub.
2. `src/chrono_quick/web/web_profiles.cpp`: the browsers. They are the lines `.target = "..."` in `patches/curl.patch` of that version; the `User-Agent` below each says its version and system. The newest Chrome for Windows is found by itself.
3. `tests/test_web_browser.cpp`: the number of browsers, and what the newest Chrome for Windows and the newest Firefox say (`tests/signatures/` of curl-impersonate has it).
4. The names of the files, when they changed (`file_name` and `fetched` in `cmake/web_browser.cmake`), and the list of licenses: is there one for everything that is in it?
5. This page: the version, `defaultProfile`, the sizes and the profile that doesn't work.
6. Test on Linux and on Windows, with the method and without it:

```bash
cmake -S . -B build-web -G Ninja -DCHRONO_QUICK_WEB_BROWSER=ON && cmake --build build-web
ctest --test-dir build-web -R test_web --output-on-failure
```

`every_profile_is_the_browser_it_says` fails for each browser that the library refuses, or that says another version or system than the list. The two tests with "first" in their name fail when names mix.

## How it is made

`CWebReader` keeps the requests and tells their answers. Each method is a `WebEngine` with a thread of its own, made at its first request: `WebQtEngine` and `WebBrowserEngine`. Both give what comes in to a `WebReceiver`, which has the limits, the file and the reasons, so these are the same for both. `WebNameLookup` asks for the name of a site before Qt does, because Qt can't break that question off when the program closes. The tests have a web server of their own (`tests/web_server.h`) and never read a website of somebody else.
