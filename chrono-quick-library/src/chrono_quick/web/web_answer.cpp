// SPDX-License-Identifier: AGPL-3.0-only
//
// WebAnswer, what a website answered to CWebReader.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#include "chrono_quick/web/web_answer.h"

#include <QCoreApplication>
#include <QRegularExpression>
#include <QStringDecoder>

#ifdef Q_OS_WIN
#include <QSettings>
#include <qt_windows.h>
#endif

#include <optional>

// --- Version ------------------------------------------------------------
// web_answer.cpp 0.0.12

// --- Version history ----------------------------------------------------
// v0.0.12: Initial release

namespace chrono_quick {

namespace {

constexpr qsizetype kWhereAPageSaysItsEncoding = 4096;

// What stands behind "charset=" in a header or a page; empty when nothing does.
QByteArray charsetIn(const QByteArray &words)
{
    static const QRegularExpression charset(QStringLiteral("charset\\s*=\\s*[\"']?\\s*([\\w.:+-]+)"),
                                            QRegularExpression::CaseInsensitiveOption);
    return charset.match(QString::fromLatin1(words)).captured(1).toLatin1();
}

// The names under which the web means another, larger encoding (WHATWG Encoding Standard).
QByteArray meantBy(const QByteArray &name)
{
    const QByteArray lower = name.toLower();
    if (lower == "iso-8859-1" || lower == "latin1" || lower == "us-ascii" || lower == "ascii")
        return "windows-1252";
    if (lower == "iso-8859-9")
        return "windows-1254";
    if (lower == "gb2312" || lower == "gbk")
        return "gb18030";
    return lower == "x-sjis" ? QByteArray("shift_jis") : lower;
}

#ifdef Q_OS_WIN
// Windows knows by itself which encodings there are, and Qt there may know only those of Unicode.
std::optional<QString> readByWindows(const QByteArray &bytes, const QByteArray &name)
{
    if (bytes.size() > INT_MAX)
        return std::nullopt;
    QString asked = QString::fromLatin1(name);
    for (int step = 0; step < 4; ++step) {
        const QSettings charset(QStringLiteral("HKEY_CLASSES_ROOT\\MIME\\Database\\Charset\\") + asked, QSettings::NativeFormat);
        const QString other = charset.value(QStringLiteral("AliasForCharset")).toString();
        if (!other.isEmpty()) {
            asked = other;
            continue;
        }
        const uint page = charset.value(QStringLiteral("InternetEncoding")).toUInt();
        if (page == 0)
            return std::nullopt;
        const int size = int(bytes.size());
        const int length = MultiByteToWideChar(page, 0, bytes.constData(), size, nullptr, 0);
        if (length <= 0)
            return std::nullopt;
        QString text(length, Qt::Uninitialized);
        MultiByteToWideChar(page, 0, bytes.constData(), size, reinterpret_cast<wchar_t *>(text.data()), length);
        return text;
    }
    return std::nullopt;
}
#endif

std::optional<QString> readAs(const QByteArray &bytes, const QByteArray &name)
{
    if (name.isEmpty())
        return std::nullopt;
    QStringDecoder decoder(meantBy(name).constData());
    if (decoder.isValid())
        return decoder.decode(bytes);
#ifdef Q_OS_WIN
    return bytes.isEmpty() ? QString() : readByWindows(bytes, meantBy(name));
#else
    return std::nullopt;
#endif
}

} // namespace

QString WebAnswer::problemText() const
{
    return problemText(problem);
}

QString WebAnswer::problemText(CWeb::Problem problem)
{
    const auto inTheLanguage = [](const char *words) { return QCoreApplication::translate("CWebReader", words); };
    switch (problem) {
    case CWeb::Problem::NoProblem:
        return {};
    case CWeb::Problem::BadAddress:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "This is not the address of a website."));
    case CWeb::Problem::BadRequest:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The request can't be sent like this."));
    case CWeb::Problem::NameNotFound:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The website was not found. Check the address and the internet connection."));
    case CWeb::Problem::NoConnection:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "No connection could be made with the website."));
    case CWeb::Problem::CertificateRefused:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The website could not prove that it is the real one: its certificate was refused."));
    case CWeb::Problem::TimeOver:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The website took too long to answer."));
    case CWeb::Problem::BrokenOff:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The connection was lost before the answer was complete."));
    case CWeb::Problem::TooManyRedirects:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The website sent the request on to another address too many times."));
    case CWeb::Problem::TooLarge:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The answer of the website is too large."));
    case CWeb::Problem::FileNotWritten:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The file could not be saved. Check the folder and the free space on the disk."));
    case CWeb::Problem::Stopped:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The request was stopped."));
    case CWeb::Problem::UnknownProfile:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "The chosen browser is not known. Choose another one."));
    case CWeb::Problem::NotInThisBuild:
        return inTheLanguage(QT_TRANSLATE_NOOP("CWebReader", "This version of the program can't read websites as a browser."));
    }
    return {};
}

QString WebAnswer::text() const
{
    // A mark at the beginning says more than any word about it.
    if (const auto marked = QStringConverter::encodingForData(bytes); marked && !bytes.startsWith('<'))
        return QStringDecoder(*marked).decode(bytes);
    if (const auto said = readAs(bytes, charsetIn(header(QStringLiteral("Content-Type")).toLatin1())))
        return *said;
    const QByteArray start = bytes.left(kWhereAPageSaysItsEncoding);
    if (const auto said = readAs(bytes, charsetIn(start)))
        return *said;
    static const QRegularExpression xml(QStringLiteral("^\\s*<\\?xml[^>]*encoding\\s*=\\s*[\"']([\\w.:+-]+)"));
    if (const auto said = readAs(bytes, xml.match(QString::fromLatin1(start)).captured(1).toLatin1()))
        return *said;
    return QUtf8StringView(bytes).isValidUtf8() ? QString::fromUtf8(bytes)
                                                : readAs(bytes, "windows-1252").value_or(QString::fromLatin1(bytes));
}

QString WebAnswer::header(const QString &name) const
{
    return headerValues(name).join(QLatin1String(", "));
}

QStringList WebAnswer::headerValues(const QString &name) const
{
    QStringList values;
    for (const auto &[each, value] : headers) {
        if (each.compare(name.toLatin1(), Qt::CaseInsensitive) == 0)
            values.append(QString::fromUtf8(value));
    }
    return values;
}

QStringList WebAnswer::headerLines() const
{
    QStringList lines;
    for (const auto &[name, value] : headers)
        lines.append(QString::fromLatin1(name) + QLatin1String(": ") + QString::fromUtf8(value));
    return lines;
}

} // namespace chrono_quick
