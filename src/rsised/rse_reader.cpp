/*
 * Copyright (c) 2022 by Viktor Ermolov <ermolovva@gmail.com>.
 *
 * This file is part of the RSiSed project, a editor of the alignment of forces
 * and means in extinguishing a fire. (RSiSed)
 *
 * RSiSed is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * RSiSed is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "rse_reader.h"
#include "../include/rectshape.h"
#include "../include/ellipseshape.h"
#include "../include/polylineshape.h"
#include "../include/curve.h"
#include "../include/textshape.h"
#include "../include/pixmapshape.h"
#include "../include/technicsshape.h"
#include "../include/equipmentshape.h"
#include "../include/buildingshape.h"

#include <QXmlStreamReader>
#include <QPen>
#include <QFont>
#include <QScopedPointer>
// #include <QStringRef>

RseReader::RseReader(QMenu *itemMenu) : m_itemMenu{itemMenu}
{
}

QRectF RseReader::getSceneRect(QIODevice *device) const
{
    QRectF sceneRect;
    QXmlStreamReader rseSceneReader;
    rseSceneReader.setDevice(device);
    rseSceneReader.readNext();
    while (!rseSceneReader.atEnd()) {
        if (rseSceneReader.isStartElement()) {
            if (rseSceneReader.name() == "Scene") {
                qreal x {0.0};
                qreal y {0.0};
                qreal width {0.0};
                qreal height {0.0};
                QXmlStreamAttributes attributes = rseSceneReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "x") {
                        x = attr.value().toFloat();
                    }
                    if (attr.name() == "y") {
                        y = attr.value().toFloat();
                    }
                    if (attr.name() == "width") {
                        width = attr.value().toFloat();
                    }
                    if (attr.name() == "height") {
                        height = attr.value().toFloat();
                    }
                }
                sceneRect.setRect(x, y, width, height);
            }
        }
        rseSceneReader.readNext();
    }
    if (sceneRect.isNull()) {
        sceneRect.setRect(0.0, 0.0, 1920.0, 1080.0);
        return sceneRect;
    } else {
        return sceneRect;
    }
}

//NOTE refactoring
QList<QGraphicsItem *> RseReader::getElement(QIODevice *device) const
{
    QList<QGraphicsItem *> itemList;
    QXmlStreamReader rseItemReader;
    rseItemReader.setDevice(device);
    rseItemReader.readNext();
    while (!rseItemReader.atEnd()) {
        if (rseItemReader.isStartElement()) {
            if (rseItemReader.name() == "rect") {
                RectShape *rectShape = new RectShape();
                rectShape->setMenu(m_itemMenu);
                qreal x {0.0};
                qreal y {0.0};
                qreal width {0.0};
                qreal height {0.0};
                qreal zValue {0.0};
                qreal m11 {0.0};
                qreal m12 {0.0};
                qreal m13 {0.0};
                qreal m21 {0.0};
                qreal m22 {0.0};
                qreal m23 {0.0};
                qreal m31 {0.0};
                qreal m32 {0.0};
                qreal m33 {0.0};
                QPen itemPen;
                QBrush itemBrush;
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "x") {
                        x = attr.value().toFloat();
                    }
                    if (attr.name() == "y") {
                        y = attr.value().toFloat();
                    }
                    if (attr.name() == "width") {
                        width = attr.value().toFloat();
                    }
                    if (attr.name() == "height") {
                        height = attr.value().toFloat();
                    }
                    if (attr.name() == "pen-color") {
                        itemPen.setColor(attr.value().toString());
                    }
                    if (attr.name() == "pen-width") {
                        itemPen.setWidth(attr.value().toInt());
                    }
                    if (attr.name() == "pen-style") {
                        itemPen.setStyle(Qt::PenStyle(attr.value().toInt()));
                    }
                    if (attr.name() == "brush-color") {
                        itemBrush.setColor(attr.value().toString());
                    }
                    if (attr.name() == "brush-style") {
                        itemBrush.setStyle(Qt::BrushStyle(attr.value().toInt()));
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                    if (attr.name() == "transform") {
                        QString attrValue = attr.value().toString();
                        QStringList transList = attrValue.split(",");
                        m11 = transList.at(0).toFloat();
                        m12 = transList.at(1).toFloat();
                        m13 = transList.at(2).toFloat();
                        m21 = transList.at(3).toFloat();
                        m22 = transList.at(4).toFloat();
                        m23 = transList.at(5).toFloat();
                        m31 = transList.at(6).toFloat();
                        m32 = transList.at(7).toFloat();
                        m33 = transList.at(8).toFloat();
                    }
                }
                rectShape->setRect(x, y, width, height);
                rectShape->setPen(itemPen);
                rectShape->setBrush(itemBrush);
                rectShape->setZValue(zValue);
                QTransform trans(m11, m12, m13, m21, m22, m23, m31, m32, m33);
                rectShape->setTransform(trans);

                itemList.append(rectShape);
            }
            if (rseItemReader.name() == "ellipse") {
                EllipseShape *ellipseShape = new EllipseShape();
                ellipseShape->setMenu(m_itemMenu);
                qreal x {0.0};
                qreal y {0.0};
                qreal width {0.0};
                qreal height {0.0};
                int startAngle {0};
                int spanAngle {0};
                qreal zValue {0.0};
                qreal m11 {0.0};
                qreal m12 {0.0};
                qreal m13 {0.0};
                qreal m21 {0.0};
                qreal m22 {0.0};
                qreal m23 {0.0};
                qreal m31 {0.0};
                qreal m32 {0.0};
                qreal m33 {0.0};
                QPen itemPen;
                QBrush itemBrush;
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "x") {
                        x = attr.value().toFloat();
                    }
                    if (attr.name() == "y") {
                        y = attr.value().toFloat();
                    }
                    if (attr.name() == "width") {
                        width = attr.value().toFloat();
                    }
                    if (attr.name() == "height") {
                        height = attr.value().toFloat();
                    }
                    if (attr.name() == "start-angle") {
                        startAngle = attr.value().toInt();
                    }
                    if (attr.name() == "span-angle") {
                        spanAngle = attr.value().toInt();
                    }
                    if (attr.name() == "pen-color") {
                        itemPen.setColor(attr.value().toString());
                    }
                    if (attr.name() == "pen-width") {
                        itemPen.setWidth(attr.value().toInt());
                    }
                    if (attr.name() == "pen-style") {
                        itemPen.setStyle(Qt::PenStyle(attr.value().toInt()));
                    }
                    if (attr.name() == "brush-color") {
                        itemBrush.setColor(attr.value().toString());
                    }
                    if (attr.name() == "brush-style") {
                        itemBrush.setStyle(Qt::BrushStyle(attr.value().toInt()));
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                    if (attr.name() == "transform") {
                        QString attrValue = attr.value().toString();
                        QStringList transList = attrValue.split(",");
                        m11 = transList.at(0).toFloat();
                        m12 = transList.at(1).toFloat();
                        m13 = transList.at(2).toFloat();
                        m21 = transList.at(3).toFloat();
                        m22 = transList.at(4).toFloat();
                        m23 = transList.at(5).toFloat();
                        m31 = transList.at(6).toFloat();
                        m32 = transList.at(7).toFloat();
                        m33 = transList.at(8).toFloat();
                    }
                }
                ellipseShape->setRect(x, y, width, height);
                ellipseShape->setStartAngle(startAngle);
                ellipseShape->setSpanAngle(spanAngle);
                ellipseShape->setPen(itemPen);
                ellipseShape->setBrush(itemBrush);
                ellipseShape->setZValue(zValue);
                QTransform trans(m11, m12, m13, m21, m22, m23, m31, m32, m33);
                ellipseShape->setTransform(trans);

                itemList.append(ellipseShape);
            }
            if (rseItemReader.name() == "line") {
                QGraphicsLineItem *line = new QGraphicsLineItem();
                line->setFlag(QGraphicsItem::ItemIsMovable, true);
                qreal x1 {0.0};
                qreal y1 {0.0};
                qreal x2 {0.0};
                qreal y2 {0.0};
                qreal zValue {0.0};
                qreal m11 {0.0};
                qreal m12 {0.0};
                qreal m13 {0.0};
                qreal m21 {0.0};
                qreal m22 {0.0};
                qreal m23 {0.0};
                qreal m31 {0.0};
                qreal m32 {0.0};
                qreal m33 {0.0};
                QPen itemPen;
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "x1") {
                        x1 = attr.value().toFloat();
                    }
                    if (attr.name() == "y1") {
                        y1 = attr.value().toFloat();
                    }
                    if (attr.name() == "x2") {
                        x2 = attr.value().toFloat();
                    }
                    if (attr.name() == "y2") {
                        y2 = attr.value().toFloat();
                    }
                    if (attr.name() == "pen-color") {
                        itemPen.setColor(attr.value().toString());
                    }
                    if (attr.name() == "pen-width") {
                        itemPen.setWidth(attr.value().toInt());
                    }
                    if (attr.name() == "pen-style") {
                        itemPen.setStyle(Qt::PenStyle(attr.value().toInt()));
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                    if (attr.name() == "transform") {
                        QString attrValue = attr.value().toString();
                        QStringList transList = attrValue.split(",");
                        m11 = transList.at(0).toFloat();
                        m12 = transList.at(1).toFloat();
                        m13 = transList.at(2).toFloat();
                        m21 = transList.at(3).toFloat();
                        m22 = transList.at(4).toFloat();
                        m23 = transList.at(5).toFloat();
                        m31 = transList.at(6).toFloat();
                        m32 = transList.at(7).toFloat();
                        m33 = transList.at(8).toFloat();
                    }
                }
                line->setLine(x1, y1, x2, y2);
                line->setPen(itemPen);
                line->setZValue(zValue);
                QTransform trans(m11, m12, m13, m21, m22, m23, m31, m32, m33);
                line->setTransform(trans);

                itemList.append(line);
            }
            if (rseItemReader.name() == "polyline") {
                PolylineShape *polylineShape = new PolylineShape(m_itemMenu);
                QPainterPath path;
                QPen itemPen;
                qreal zValue {0.0};
                qreal m11 {0.0};
                qreal m12 {0.0};
                qreal m13 {0.0};
                qreal m21 {0.0};
                qreal m22 {0.0};
                qreal m23 {0.0};
                qreal m31 {0.0};
                qreal m32 {0.0};
                qreal m33 {0.0};
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "m") {
                        QString attrValue = attr.value().toString();
                        QStringList point = attrValue.split(",");
                        QPointF startPoint(point.at(0).toFloat(), point.at(1).toFloat());
                        path.moveTo(startPoint);
                    }
                    if (attr.name() == "l") {
                        QString attrValue = attr.value().toString();
                        QStringList linePoints = attrValue.split(" ");
                        for (int i = 0; i < linePoints.count(); i++) {
                            QStringList point = linePoints.at(i).split(",");
                            QPointF pathPoint(point.at(0).toFloat(), point.at(1).toFloat());
                            path.lineTo(pathPoint);
                        }
                    }
                    if (attr.name() == "pen-color") {
                        itemPen.setColor(attr.value().toString());
                    }
                    if (attr.name() == "pen-width") {
                        itemPen.setWidth(attr.value().toInt());
                    }
                    if (attr.name() == "pen-style") {
                        itemPen.setStyle(Qt::PenStyle(attr.value().toInt()));
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                    if (attr.name() == "transform") {
                        QString attrValue = attr.value().toString();
                        QStringList transList = attrValue.split(",");
                        m11 = transList.at(0).toFloat();
                        m12 = transList.at(1).toFloat();
                        m13 = transList.at(2).toFloat();
                        m21 = transList.at(3).toFloat();
                        m22 = transList.at(4).toFloat();
                        m23 = transList.at(5).toFloat();
                        m31 = transList.at(6).toFloat();
                        m32 = transList.at(7).toFloat();
                        m33 = transList.at(8).toFloat();
                    }
                }
                polylineShape->setPath(path);
                polylineShape->setPen(itemPen);
                polylineShape->setZValue(zValue);
                QTransform trans(m11, m12, m13, m21, m22, m23, m31, m32, m33);
                polylineShape->setTransform(trans);
                itemList.append(polylineShape);
            }
            if (rseItemReader.name() == "curve") {
                Curve *curveShape = new Curve(m_itemMenu);
                QPainterPath path;
                QPen itemPen;
                qreal zValue {0.0};
                qreal m11 {0.0};
                qreal m12 {0.0};
                qreal m13 {0.0};
                qreal m21 {0.0};
                qreal m22 {0.0};
                qreal m23 {0.0};
                qreal m31 {0.0};
                qreal m32 {0.0};
                qreal m33 {0.0};
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "m") {
                        QString attrValue = attr.value().toString();
                        QStringList point = attrValue.split(",");
                        QPointF startPoint(point.at(0).toFloat(), point.at(1).toFloat());
                        path.moveTo(startPoint);
                    }
                    if (attr.name() == "c") {
                        QString attrValue = attr.value().toString();
                        QStringList curvePoints = attrValue.split(" ");
                        for (int i = 0; i < curvePoints.count(); i += 3) {
                            QStringList ctr_1_List = curvePoints.at(i).split(",");
                            QPointF ctr_1_Point(ctr_1_List.at(0).toFloat(), ctr_1_List.at(1).toFloat());
                            QStringList ctr_2_List = curvePoints.at(i + 1).split(",");
                            QPointF ctr_2_Point(ctr_2_List.at(0).toFloat(), ctr_2_List.at(1).toFloat());
                            QStringList curveList = curvePoints.at(i + 2).split(",");
                            QPointF curvePoint(curveList.at(0).toFloat(), curveList.at(1).toFloat());
                            path.cubicTo(ctr_1_Point, ctr_2_Point, curvePoint);
                        }
                    }
                    if (attr.name() == "pen-color") {
                        itemPen.setColor(attr.value().toString());
                    }
                    if (attr.name() == "pen-width") {
                        itemPen.setWidth(attr.value().toInt());
                    }
                    if (attr.name() == "pen-style") {
                        itemPen.setStyle(Qt::PenStyle(attr.value().toInt()));
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                    if (attr.name() == "transform") {
                        QString attrValue = attr.value().toString();
                        QStringList transList = attrValue.split(",");
                        m11 = transList.at(0).toFloat();
                        m12 = transList.at(1).toFloat();
                        m13 = transList.at(2).toFloat();
                        m21 = transList.at(3).toFloat();
                        m22 = transList.at(4).toFloat();
                        m23 = transList.at(5).toFloat();
                        m31 = transList.at(6).toFloat();
                        m32 = transList.at(7).toFloat();
                        m33 = transList.at(8).toFloat();
                    }
                }
                curveShape->setPath(path);
                curveShape->setPen(itemPen);
                curveShape->setZValue(zValue);
                QTransform trans(m11, m12, m13, m21, m22, m23, m31, m32, m33);
                curveShape->setTransform(trans);
                itemList.append(curveShape);
            }
            if (rseItemReader.name() == "text") {
                qreal x {0.0};
                qreal y {0.0};
                qreal zValue {0.0};
                int fontSize {0};
                bool bold {false};
                bool italic {false};
                bool underline {false};
                QFont font;
                QColor colorText;
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "x") {
                        x = attr.value().toFloat();
                    }
                    if (attr.name() == "y") {
                        y = attr.value().toFloat();
                    }
                    if (attr.name() == "font") {
                        font = attr.value().toString();
                    }
                    if (attr.name() == "font-size") {
                        fontSize = attr.value().toInt();
                    }
                    if (attr.name() == "bold") {
                        bold = attr.value().toInt();
                    }
                    if (attr.name() == "italic") {
                        italic = attr.value().toInt();
                    }
                    if (attr.name() == "underline") {
                        underline = attr.value().toInt();
                    }
                    if (attr.name() == "color") {
                        colorText = attr.value().toString();
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                }
                QString text(rseItemReader.readElementText());
                TextShape *textShape = new TextShape(m_itemMenu);
                textShape->setPlainText(text);
                textShape->setPos(x, y);
                font.setPointSize(fontSize);
                if (bold) {
                    font.setBold(true);
                }
                if (italic) {
                    font.setItalic(true);
                }
                if (underline) {
                    font.setUnderline(true);
                }
                textShape->setFont(font);
                textShape->setDefaultTextColor(colorText);
                textShape->setZValue(zValue);
                itemList.append(textShape);
            }
            if (rseItemReader.name() == "pixmap") {
                qreal x {0.0};
                qreal y {0.0};
                qreal width {0.0};
                qreal height {0.0};
                qreal zValue {0.0};
                qreal m11 {0.0};
                qreal m12 {0.0};
                qreal m13 {0.0};
                qreal m21 {0.0};
                qreal m22 {0.0};
                qreal m23 {0.0};
                qreal m31 {0.0};
                qreal m32 {0.0};
                qreal m33 {0.0};
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "x") {
                        x = attr.value().toFloat();
                    }
                    if (attr.name() == "y") {
                        y = attr.value().toFloat();
                    }
                    if (attr.name() == "width") {
                        width = attr.value().toFloat();
                    }
                    if (attr.name() == "height") {
                        height = attr.value().toFloat();
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                    if (attr.name() == "transform") {
                        QString attrValue = attr.value().toString();
                        QStringList transList = attrValue.split(",");
                        m11 = transList.at(0).toFloat();
                        m12 = transList.at(1).toFloat();
                        m13 = transList.at(2).toFloat();
                        m21 = transList.at(3).toFloat();
                        m22 = transList.at(4).toFloat();
                        m23 = transList.at(5).toFloat();
                        m31 = transList.at(6).toFloat();
                        m32 = transList.at(7).toFloat();
                        m33 = transList.at(8).toFloat();
                    }
                }
                const QString base64Pixmap(rseItemReader.readElementText());
                const QByteArray &pixmapArray = QByteArray::fromBase64(base64Pixmap.toLatin1());
                QPixmap pixmap(width, height);
                pixmap.loadFromData(pixmapArray);
                PixmapShape *pixmapShape = new PixmapShape();
                pixmapShape->setPixmap(pixmap);
                pixmapShape->setPos(QPointF(x, y));
                pixmapShape->setZValue(zValue);
                QTransform trans(m11, m12, m13, m21, m22, m23, m31, m32, m33);
                pixmapShape->setTransform(trans);

                itemList.append(pixmapShape);
            }
            if (rseItemReader.name() == "technics_shape") {
                qreal x {0.0};
                qreal y {0.0};
                qreal itemLeft {0.0};
                qreal itemTop {0.0};
                qreal width {0.0};
                qreal height {0.0};
                TechnicsShape::ShapeType shapeType = TechnicsShape::Base;
                qreal zValue {0.0};
                qreal m11 {0.0};
                qreal m12 {0.0};
                qreal m13 {0.0};
                qreal m21 {0.0};
                qreal m22 {0.0};
                qreal m23 {0.0};
                qreal m31 {0.0};
                qreal m32 {0.0};
                qreal m33 {0.0};
                QString shapeText;
                bool pipes{false};
                bool collector{false};
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "x") {
                        x = attr.value().toFloat();
                    }
                    if (attr.name() == "y") {
                        y = attr.value().toFloat();
                    }
                    if (attr.name() == "item_left") {
                        itemLeft = attr.value().toFloat();
                    }
                    if (attr.name() == "item_top") {
                        itemTop = attr.value().toFloat();
                    }
                    if (attr.name() == "width") {
                        width = attr.value().toFloat();
                    }
                    if (attr.name() == "height") {
                        height = attr.value().toFloat();
                    }
                    if (attr.name() == "shape_type") {
                        shapeType = TechnicsShape::ShapeType(attr.value().toInt());
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                    if (attr.name() == "transform") {
                        QString attrValue = attr.value().toString();
                        QStringList transList = attrValue.split(",");
                        m11 = transList.at(0).toFloat();
                        m12 = transList.at(1).toFloat();
                        m13 = transList.at(2).toFloat();
                        m21 = transList.at(3).toFloat();
                        m22 = transList.at(4).toFloat();
                        m23 = transList.at(5).toFloat();
                        m31 = transList.at(6).toFloat();
                        m32 = transList.at(7).toFloat();
                        m33 = transList.at(8).toFloat();
                    }
                    if (attr.name() == "text") {
                        shapeText.append(attr.value());
                    }
                    if (shapeType == TechnicsShape::Tanker
                        || shapeType == TechnicsShape::PumpHose
                        || shapeType == TechnicsShape::FirstAid
                        || shapeType == TechnicsShape::Emergency
                        || shapeType == TechnicsShape::PumpStat
                        || shapeType == TechnicsShape::LafetTanker
                        || shapeType == TechnicsShape::Aerodrome
                        || shapeType == TechnicsShape::Foam
                        || shapeType == TechnicsShape::Combo) {
                        if (attr.name() == "pipes") {
                            pipes = attr.value().toInt();
                        }
                        if (attr.name() == "collector") {
                            collector = attr.value().toInt();
                        }
                    }
                }

                TechnicsShape *p_technicsShape = TechnicsShape::createTechnicsShape(shapeType);
                p_technicsShape->setMenu(m_itemMenu);
                p_technicsShape->setPos(QPointF(x, y));
                p_technicsShape->setRect(QRectF(itemLeft, itemTop, width, height));
                p_technicsShape->setZValue(zValue);
                QTransform trans(m11, m12, m13, m21, m22, m23, m31, m32, m33);
                p_technicsShape->setTransform(trans);
                if (!shapeText.isEmpty())
                    p_technicsShape->setText(shapeText);
                if (TankerShape *p_tankershape = dynamic_cast<TankerShape *>(p_technicsShape)) {
                    p_tankershape->setPipes(pipes);
                    p_tankershape->setCollector(collector);
                }
                if (PumpHoseShape *p_pumpHoseShape = dynamic_cast<PumpHoseShape *>(p_technicsShape)) {
                    p_pumpHoseShape->setPipes(pipes);
                    p_pumpHoseShape->setCollector(collector);
                }
                if (FirstAidShape *p_firstAidShape = dynamic_cast<FirstAidShape *>(p_technicsShape)) {
                    p_firstAidShape->setPipes(pipes);
                    p_firstAidShape->setCollector(collector);
                }
                if (EmergencyShape *p_emergencyShape = dynamic_cast<EmergencyShape *>(p_technicsShape)) {
                    p_emergencyShape->setPipes(pipes);
                    p_emergencyShape->setCollector(collector);
                }
                if (PumpStatShape *p_pumpStatShape = dynamic_cast<PumpStatShape *>(p_technicsShape)) {
                    p_pumpStatShape->setPipes(pipes);
                    p_pumpStatShape->setCollector(collector);
                }
                if (LafetTankerShape *p_lafetTankerShape = dynamic_cast<LafetTankerShape *>(p_technicsShape)) {
                    p_lafetTankerShape->setPipes(pipes);
                    p_lafetTankerShape->setCollector(collector);
                }
                if (AerodromeShape *p_aerodromeShape = dynamic_cast<AerodromeShape *>(p_technicsShape)) {
                    p_aerodromeShape->setPipes(pipes);
                    p_aerodromeShape->setCollector(collector);
                }
                if (FoamShape *p_foamShape = dynamic_cast<FoamShape *>(p_technicsShape)) {
                    p_foamShape->setPipes(pipes);
                    p_foamShape->setCollector(collector);
                }
                if (ComboShape *p_comboShape = dynamic_cast<ComboShape *>(p_technicsShape)) {
                    p_comboShape->setPipes(pipes);
                    p_comboShape->setCollector(collector);
                }

                itemList.append(p_technicsShape);
            }
            if (rseItemReader.name() == "equipment_shape") {
                qreal x {0.0};
                qreal y {0.0};
                qreal itemLeft {0.0};
                qreal itemTop {0.0};
                qreal width {0.0};
                qreal height {0.0};
                EquipmentShape::ShapeType shapeType = EquipmentShape::Nosepiece;
                qreal zValue{0.0};
                qreal m11 {0.0};
                qreal m12 {0.0};
                qreal m13 {0.0};
                qreal m21 {0.0};
                qreal m22 {0.0};
                qreal m23 {0.0};
                qreal m31 {0.0};
                qreal m32 {0.0};
                qreal m33 {0.0};
                QString consumption{};
                QString nominalDiameter{};
                NosepieceShape::SubstanceType substance{NosepieceShape::NoneSubstance};
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "x") {
                        x = attr.value().toFloat();
                    }
                    if (attr.name() == "y") {
                        y = attr.value().toFloat();
                    }
                    if (attr.name() == "item_left") {
                        itemLeft = attr.value().toFloat();
                    }
                    if (attr.name() == "item_top") {
                        itemTop = attr.value().toFloat();
                    }
                    if (attr.name() == "width") {
                        width = attr.value().toFloat();
                    }
                    if (attr.name() == "height") {
                        height = attr.value().toFloat();
                    }
                    if (attr.name() == "shape_type") {
                        shapeType = EquipmentShape::ShapeType(attr.value().toInt());
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                    if (attr.name() == "transform") {
                        QString attrValue = attr.value().toString();
                        QStringList transList = attrValue.split(",");
                        m11 = transList.at(0).toFloat();
                        m12 = transList.at(1).toFloat();
                        m13 = transList.at(2).toFloat();
                        m21 = transList.at(3).toFloat();
                        m22 = transList.at(4).toFloat();
                        m23 = transList.at(5).toFloat();
                        m31 = transList.at(6).toFloat();
                        m32 = transList.at(7).toFloat();
                        m33 = transList.at(8).toFloat();
                    }
                    if (shapeType == EquipmentShape::Nosepiece) {
                        if (attr.name() == "consumption") {
                            consumption = attr.value().toString();
                        }
                        if (attr.name() == "nominal_diameter") {
                            nominalDiameter = attr.value().toString();
                        }
                        if (attr.name() == "substance") {
                            substance = NosepieceShape::SubstanceType(attr.value().toInt());
                        }
                    }
                }

                EquipmentShape *p_equipmentShape{EquipmentShape::createEquipmentShape(shapeType)};
                p_equipmentShape->setMenu(m_itemMenu);
                if (NosepieceShape *p_nosepieceShape = dynamic_cast<NosepieceShape *>(p_equipmentShape)) {
                    p_nosepieceShape->setTextItem(NosepieceShape::Consumption, consumption);
                    p_nosepieceShape->setTextItem(NosepieceShape::NominalDiameter, nominalDiameter);
                    p_nosepieceShape->setSubstanceType(substance);
                }
                p_equipmentShape->setPos(QPointF(x, y));
                p_equipmentShape->setRect(QRectF(itemLeft, itemTop, width, height));
                p_equipmentShape->setZValue(zValue);
                QTransform trans(m11, m12, m13, m21, m22, m23, m31, m32, m33);
                p_equipmentShape->setTransform(trans);
                
                itemList.append(p_equipmentShape);
            }
            if (rseItemReader.name() == "building_shape") {
                qreal x {0.0};
                qreal y {0.0};
                qreal itemLeft {0.0};
                qreal itemTop {0.0};
                qreal width {0.0};
                qreal height {0.0};
                BuildingShape::ShapeType shapeType = BuildingShape::Wall;
                qreal zValue {0.0};
                qreal m11 {0.0};
                qreal m12 {0.0};
                qreal m13 {0.0};
                qreal m21 {0.0};
                qreal m22 {0.0};
                qreal m23 {0.0};
                qreal m31 {0.0};
                qreal m32 {0.0};
                qreal m33 {0.0};
                QPen itemPen;
                QBrush itemBrush;
                DoorShape::DoorState doorState{DoorShape::Open};
                DoorShape::LeafPosition leafPosition{DoorShape::Right};
                QXmlStreamAttributes attributes = rseItemReader.attributes();
                for (const QXmlStreamAttribute &attr : qAsConst(attributes)) {
                    if (attr.name() == "x") {
                        x = attr.value().toFloat();
                    }
                    if (attr.name() == "y") {
                        y = attr.value().toFloat();
                    }
                    if (attr.name() == "item_left") {
                        itemLeft = attr.value().toFloat();
                    }
                    if (attr.name() == "item_top") {
                        itemTop = attr.value().toFloat();
                    }
                    if (attr.name() == "width") {
                        width = attr.value().toFloat();
                    }
                    if (attr.name() == "height") {
                        height = attr.value().toFloat();
                    }
                    if (attr.name() == "pen-color") {
                        itemPen.setColor(attr.value().toString());
                    }
                    if (attr.name() == "pen-width") {
                        itemPen.setWidth(attr.value().toInt());
                    }
                    if (attr.name() == "brush-color") {
                        itemBrush.setColor(attr.value().toString());
                    }
                    if (attr.name() == "brush-style") {
                        itemBrush.setStyle(Qt::BrushStyle(attr.value().toInt()));
                    }
                    if (attr.name() == "shape_type") {
                        shapeType = BuildingShape::ShapeType(attr.value().toInt());
                    }
                    if (attr.name() == "z") {
                        zValue = attr.value().toFloat();
                    }
                    if (attr.name() == "transform") {
                        QString attrValue = attr.value().toString();
                        QStringList transList = attrValue.split(",");
                        m11 = transList.at(0).toFloat();
                        m12 = transList.at(1).toFloat();
                        m13 = transList.at(2).toFloat();
                        m21 = transList.at(3).toFloat();
                        m22 = transList.at(4).toFloat();
                        m23 = transList.at(5).toFloat();
                        m33 = transList.at(6).toFloat();
                    }
                    if (shapeType == BuildingShape::Door) {
                        if (attr.name() == "door-state") {
                            doorState = DoorShape::DoorState(attr.value().toInt());
                        }
                        if (attr.name() == "leaf-position") {
                            leafPosition = DoorShape::LeafPosition(attr.value().toInt());
                        }
                    }
                }
                BuildingShape *buildingShape = BuildingShape::createBuildingShape(shapeType);
                buildingShape->setMenu(m_itemMenu);
                buildingShape->setPos(QPointF(x, y));
                buildingShape->setRect(QRectF(itemLeft, itemTop, width, height));
                buildingShape->setPen(itemPen);
                buildingShape->setBrush(itemBrush);
                buildingShape->setZValue(zValue);
                QTransform trans(m11, m12, m13, m21, m22, m23, m31, m32, m33);
                buildingShape->setTransform(trans);
                if (DoorShape *p_doorShape = dynamic_cast<DoorShape *>(buildingShape)) {
                    p_doorShape->setDoorState(doorState);
                    p_doorShape->setLeafPosition(leafPosition);
                }

                itemList.append(buildingShape);
            }
        }
        rseItemReader.readNext();
    }

    return itemList;
}
