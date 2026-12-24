/*
 * Copyright (C) 2026 ksnip contributors
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#ifndef KSNIP_IMAGEAREASELECTOR_H
#define KSNIP_IMAGEAREASELECTOR_H

#include <functional>

#include <QPointer>
#include <QRectF>
#include <QWidget>

class QGraphicsPixmapItem;
class QGraphicsView;
class QShortcut;

/*
 * Selection of an area of the image, drawn on top of the view of the current kImageAnnotator tab.
 * The area is kept in scene coordinates, so it follows zooming and scrolling.
 */
class ImageAreaSelector : public QWidget
{
	Q_OBJECT
public:
	explicit ImageAreaSelector(QWidget *annotator);
	~ImageAreaSelector() override = default;
	bool hasSelection() const;
	bool isEverythingSelected() const;
	QRectF selectedRect() const;
	QImage selectedImage(const QColor &background) const;
	void selectAll();
	void startAreaSelection();
	void clear();
	void insertWithoutShadow(const std::function<void()> &insert) const;

signals:
	void selectionChanged(bool hasSelection) const;

protected:
	bool eventFilter(QObject *watched, QEvent *event) override;
	void paintEvent(QPaintEvent *event) override;
	void mousePressEvent(QMouseEvent *event) override;
	void mouseMoveEvent(QMouseEvent *event) override;
	void mouseReleaseEvent(QMouseEvent *event) override;
	void wheelEvent(QWheelEvent *event) override;

private:
	QWidget *mAnnotator;
	QPointer<QGraphicsView> mView;
	QShortcut *mEscapeShortcut;
	QRectF mRect;
	QRect mPaintedRect;
	QPointF mStartPosition;
	bool mIsSelectingArea;
	bool mIsMouseDown;

	bool attachToCurrentView();
	void focusChanged(QWidget *old, QWidget *now);
	void updateGeometryAndArea();
	void setRect(const QRectF &rect);
	void setSelectingArea(bool enabled);
	QGraphicsView *currentView() const;
	QGraphicsPixmapItem *imageItem() const;
	QRectF imageRect() const;
	QRect viewRect() const;
	QPointF scenePosition(const QMouseEvent *event) const;
};

#endif //KSNIP_IMAGEAREASELECTOR_H
