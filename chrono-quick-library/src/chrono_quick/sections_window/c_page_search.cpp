// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono Quick library, shared by every Chrono program.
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
#include "chrono_quick/sections_window/c_page_search.h"

#include <QFont>
#include <QQuickItem>
#include <QTextDocument>
#include <QTextLayout>

#include <algorithm>
#include <functional>

// --- Version ------------------------------------------------------------
// c_page_search.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

QString plainTextOf(const QQuickItem* item)
{
    const QString text = item->property("text").toString();
    if (!Qt::mightBeRichText(text))
        return text;
    QTextDocument document;
    document.setHtml(text);
    return document.toPlainText();
}

QStringList choicesOf(QQuickItem* dropDown)
{
    QStringList choices;
    const int count = dropDown->property("count").toInt();
    for (int index = 0; index < count; ++index) {
        QString text;
        QMetaObject::invokeMethod(dropDown, "textAt", Q_RETURN_ARG(QString, text), Q_ARG(int, index));
        choices.append(text);
    }
    return choices;
}

// Goes through what the page shows; `found` gets each text or dropdown with its words, and says whether to go on.
bool walk(QQuickItem* item, const std::function<bool(QQuickItem*, const QStringList&)>& found)
{
    if (!item->isVisible() || item->property("isLeftOutOfSearch").toBool())
        return true;
    if (item->inherits("QQuickComboBox"))
        return found(item, choicesOf(item));
    if (item->inherits("QQuickTextInput") || item->inherits("QQuickTextEdit"))
        return true;
    if (item->inherits("QQuickText"))
        return found(item, {plainTextOf(item)});
    const QList<QQuickItem*> children = item->childItems();
    return std::all_of(children.cbegin(), children.cend(), [&found](QQuickItem* each) { return walk(each, found); });
}

// Everything on a page that is not the open one says that it doesn't show: what hides the page, the page itself or something it stands
// in, shows as long as this lives.
class Shown
{
public:
    explicit Shown(QQuickItem* page)
    {
        while (!page->isVisible()) {
            QQuickItem* hidden = page;
            while (hidden->parentItem() != nullptr && !hidden->parentItem()->isVisible())
                hidden = hidden->parentItem();
            hidden->setVisible(true);
            if (!hidden->isVisible())
                return;
            m_hidden.append(hidden);
        }
    }
    ~Shown()
    {
        for (QQuickItem* each : std::as_const(m_hidden))
            each->setVisible(false);
    }
    Q_DISABLE_COPY_MOVE(Shown)

private:
    QList<QQuickItem*> m_hidden;
};

bool isAnywhere(QQuickItem* page, const std::function<bool(const QString&)>& isIt)
{
    if (page == nullptr)
        return false;
    const Shown shown(page);
    return !walk(page, [&isIt](QQuickItem*, const QStringList& texts) { return std::none_of(texts.cbegin(), texts.cend(), isIt); });
}

// Where the words stand in the text, laid out as the text itself is.
QVariantList rectangles(const QQuickItem* item, const QString& words)
{
    const QString text = plainTextOf(item);
    const QFont font = item->property("font").value<QFont>();
    const bool wraps = item->property("wrapMode").toInt() != 0;
    const int alignment = item->property("effectiveHorizontalAlignment").toInt();
    const double left = item->property("leftPadding").toDouble();
    const double width = item->width() - left - item->property("rightPadding").toDouble();
    QVariantList all;
    double top = item->property("topPadding").toDouble();
    const double room = item->height() - top - item->property("bottomPadding").toDouble();
    if (item->property("verticalAlignment").toInt() == Qt::AlignVCenter)
        top += (room - item->property("contentHeight").toDouble()) / 2;
    for (const QString& paragraph : text.split(QLatin1Char('\n'))) {
        QTextLayout layout(paragraph, font);
        layout.beginLayout();
        for (QTextLine line = layout.createLine(); line.isValid(); line = layout.createLine()) {
            line.setLineWidth(wraps ? width : 1 << 20);
            line.setPosition(QPointF(0, top));
            top += line.height();
        }
        layout.endLayout();
        for (qsizetype at = paragraph.indexOf(words, 0, Qt::CaseInsensitive); at >= 0; at = paragraph.indexOf(words, at + words.size(), Qt::CaseInsensitive)) {
            const auto end = static_cast<int>(at + words.size());
            for (int place = static_cast<int>(at); place < end;) {
                const QTextLine line = layout.lineForTextPosition(place);
                if (!line.isValid())
                    break;
                const int stop = std::min(end, line.textStart() + line.textLength());
                const double shift = alignment == Qt::AlignHCenter ? (width - line.naturalTextWidth()) / 2
                                     : alignment == Qt::AlignRight ? width - line.naturalTextWidth() : 0;
                const double from = line.cursorToX(place);
                const double to = line.cursorToX(stop);
                all.append(QRectF(left + shift + std::min(from, to), line.y(), std::abs(to - from), line.height()));
                place = std::max(stop, place + 1);
            }
        }
    }
    return all;
}

} // namespace

CPageSearch::CPageSearch(QObject* parent) : QObject(parent) {}

bool CPageSearch::matches(QQuickItem* page, const QString& words)
{
    return isAnywhere(page, [&words](const QString& text) { return text.contains(words, Qt::CaseInsensitive); });
}

bool CPageSearch::matchesWhole(QQuickItem* page, const QString& words)
{
    return isAnywhere(page, [&words](const QString& text) { return text.compare(words, Qt::CaseInsensitive) == 0; });
}

QVariantList CPageSearch::places(QQuickItem* page, const QString& words)
{
    QVariantList whole;
    QVariantList others;
    if (page == nullptr || words.isEmpty())
        return {};
    walk(page, [&](QQuickItem* item, const QStringList& texts) {
        if (std::none_of(texts.cbegin(), texts.cend(), [&words](const QString& text) { return text.contains(words, Qt::CaseInsensitive); }))
            return true;
        QVariantMap place{{QStringLiteral("item"), QVariant::fromValue(item)}};
        if (item->inherits("QQuickText"))
            place.insert(QStringLiteral("places"), rectangles(item, words));
        const bool isWhole = std::any_of(texts.cbegin(), texts.cend(), [&words](const QString& text) { return text.compare(words, Qt::CaseInsensitive) == 0; });
        (isWhole ? whole : others).append(place);
        return true;
    });
    return whole + others;
}

} // namespace chrono_quick
