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

#include "ImageAreaSelector.h"

#include <QApplication>
#include <QGraphicsPixmapItem>
#include <QGraphicsView>
#include <QMouseEvent>
#include <QPainter>
#include <QShortcut>
#include <QTabWidget>

ImageAreaSelector::ImageAreaSelector(QWidget *annotator) :
	QWidget(annotator),
	mAnnotator(annotator),
	mEscapeShortcut(new QShortcut(Qt::Key_Escape, annotator)),
	mIsSelectingArea(false),
	mIsMouseDown(false)
{
	setAttribute(Qt::WA_TransparentForMouseEvents);
	setFocusPolicy(Qt::NoFocus);
	setCursor(Qt::CrossCursor);
	hide();

	mEscapeShortcut->setEnabled(false);
	connect(mEscapeShortcut, &QShortcut::activated, this, &ImageAreaSelector::clear);
	connect(qApp, &QApplication::focusChanged, this, &ImageAreaSelector::focusChanged);
}

bool ImageAreaSelector::hasSelection() const
{
	return !selectedRect().isEmpty();
}

bool ImageAreaSelector::isEverythingSelected() const
{
	return hasSelection() && selectedRect() == imageRect();
}

QRectF ImageAreaSelector::selectedRect() const
{
	return mRect.isEmpty() ? QRectF() : mRect.intersected(imageRect()); // The image might be smaller by now
}

QImage ImageAreaSelector::selectedImage(const QColor &background) const
{
	if (!hasSelection()) {
		return {};
	}

	auto rect = selectedRect();
	auto scaleFactor = qGuiApp->devicePixelRatio();
	QImage image((rect.size() * scaleFactor).toSize(), QImage::Format_ARGB32_Premultiplied);
	image.fill(background);
	image.setDevicePixelRatio(scaleFactor);

	QPainter painter(&image);
	painter.setRenderHint(QPainter::Antialiasing);
	mView->scene()->render(&painter, QRectF(QPointF(0, 0), rect.size()), rect);
	return image;
}

void ImageAreaSelector::selectAll()
{
	if (attachToCurrentView()) {
		setSelectingArea(false);
		setRect(imageRect());
	}
}

void ImageAreaSelector::startAreaSelection()
{
	if (attachToCurrentView()) {
		setRect({});
		setSelectingArea(true);
	}
}

void ImageAreaSelector::clear()
{
	setSelectingArea(false);
	setRect({});
}

void ImageAreaSelector::insertWithoutShadow(const std::function<void()> &insert) const
{
	auto scene = mView != nullptr ? mView->scene() : nullptr;
	if (scene == nullptr) {
		return;
	}

	auto itemsBefore = scene->items();
	insert();
	for (auto item : scene->items()) {
		if (!itemsBefore.contains(item)) {
			item->setGraphicsEffect(nullptr);
		}
	}
}

bool ImageAreaSelector::eventFilter(QObject *watched, QEvent *event)
{
	if (event->type() == QEvent::ShortcutOverride) {
		// While a text annotation is edited these keys belong to the text and not to the image
		auto view = qobject_cast<QGraphicsView *>(watched);
		auto keyEvent = static_cast<QKeyEvent *>(event);
		auto isEditingText = view != nullptr && view->scene() != nullptr && view->scene()->focusItem() != nullptr;
		if (isEditingText && (keyEvent->matches(QKeySequence::Copy) || keyEvent->matches(QKeySequence::Cut) ||
				keyEvent->matches(QKeySequence::Paste) || keyEvent->matches(QKeySequence::SelectAll))) {
			event->accept();
			return true;
		}
	} else if (mView != nullptr && watched == mView && event->type() == QEvent::Hide && !event->spontaneous()) {
		clear(); // Another tab or for example the cropper was opened
	} else if (mView != nullptr && watched == mView->viewport()) {
		if (event->type() == QEvent::Paint || event->type() == QEvent::Resize) {
			updateGeometryAndArea();
		} else if (event->type() == QEvent::MouseButtonPress && static_cast<QMouseEvent *>(event)->button() == Qt::LeftButton) {
			clear();
		}
	}
	return QWidget::eventFilter(watched, event);
}

void ImageAreaSelector::paintEvent(QPaintEvent *event)
{
	Q_UNUSED(event)

	mPaintedRect = viewRect();
	if (mPaintedRect.isEmpty()) {
		return;
	}

	auto frame = mPaintedRect.adjusted(0, 0, -1, -1);
	QPainter painter(this);
	painter.fillRect(frame, QColor(72, 185, 199, 50));
	painter.setPen(Qt::white);
	painter.drawRect(frame);
	painter.setPen(QPen(Qt::black, 1, Qt::DashLine));
	painter.drawRect(frame);
}

void ImageAreaSelector::mousePressEvent(QMouseEvent *event)
{
	if (event->button() == Qt::LeftButton) {
		mIsMouseDown = true;
		mStartPosition = scenePosition(event);
		setRect({});
	}
}

void ImageAreaSelector::mouseMoveEvent(QMouseEvent *event)
{
	if (mIsMouseDown) {
		auto rect = QRectF(mStartPosition, scenePosition(event)).normalized();
		setRect(QRectF(rect.toAlignedRect()).intersected(imageRect()));
	}
}

void ImageAreaSelector::mouseReleaseEvent(QMouseEvent *event)
{
	if (event->button() == Qt::LeftButton && mIsMouseDown) {
		setSelectingArea(false);
	}
}

void ImageAreaSelector::wheelEvent(QWheelEvent *event)
{
	if (mView != nullptr) {
		QCoreApplication::sendEvent(mView->viewport(), event);
	}
}

bool ImageAreaSelector::attachToCurrentView()
{
	auto view = currentView();
	if (view != mView) {
		clear();
		if (mView != nullptr) {
			mView->viewport()->removeEventFilter(this);
		}
		mView = view;
	}

	if (mView == nullptr || imageItem() == nullptr) {
		return false;
	}

	mView->installEventFilter(this);
	mView->viewport()->installEventFilter(this);
	return true;
}

void ImageAreaSelector::focusChanged(QWidget *old, QWidget *now)
{
	Q_UNUSED(old)

	auto view = qobject_cast<QGraphicsView *>(now);
	if (view != nullptr && mAnnotator->isAncestorOf(view)) {
		view->installEventFilter(this);
	}
}

void ImageAreaSelector::updateGeometryAndArea()
{
	auto viewport = mView->viewport();
	QRect viewportGeometry(viewport->mapTo(mAnnotator, QPoint(0, 0)), viewport->size());
	if (geometry() != viewportGeometry) {
		setGeometry(viewportGeometry);
	}
	if (viewRect() != mPaintedRect) { // Updating always would repaint the viewport below and end up here again
		update();
	}
}

void ImageAreaSelector::setRect(const QRectF &rect)
{
	auto hadSelection = !mRect.isEmpty();
	mRect = rect;
	auto hasSelection = !mRect.isEmpty();

	auto isActive = hasSelection || mIsSelectingArea;
	mEscapeShortcut->setEnabled(isActive);
	setVisible(isActive);
	if (isActive) {
		updateGeometryAndArea();
		raise();
		update();
	}

	if (hadSelection != hasSelection) {
		emit selectionChanged(hasSelection);
	}
}

void ImageAreaSelector::setSelectingArea(bool enabled)
{
	mIsSelectingArea = enabled;
	mIsMouseDown = false;
	setAttribute(Qt::WA_TransparentForMouseEvents, !enabled);
	setRect(mRect);
}

QGraphicsView *ImageAreaSelector::currentView() const
{
	for (auto tabWidget : mAnnotator->findChildren<QTabWidget *>()) {
		auto tab = tabWidget->currentWidget();
		auto view = tab != nullptr ? tab->findChild<QGraphicsView *>() : nullptr;
		if (view != nullptr && view->isVisibleTo(mAnnotator)) {
			return view;
		}
	}
	return nullptr;
}

QGraphicsPixmapItem *ImageAreaSelector::imageItem() const
{
	if (mView != nullptr && mView->scene() != nullptr) {
		for (auto item : mView->scene()->items()) {
			auto pixmapItem = dynamic_cast<QGraphicsPixmapItem *>(item);
			if (pixmapItem != nullptr) {
				return pixmapItem;
			}
		}
	}
	return nullptr;
}

QRectF ImageAreaSelector::imageRect() const
{
	// The bounding rect in scene coordinates would include the margins of image effects
	auto item = imageItem();
	return item != nullptr ? item->mapRectToScene(item->boundingRect()) : QRectF();
}

QRect ImageAreaSelector::viewRect() const
{
	auto rect = selectedRect();
	return rect.isEmpty() || mView == nullptr ? QRect() : mView->mapFromScene(rect).boundingRect();
}

QPointF ImageAreaSelector::scenePosition(const QMouseEvent *event) const
{
	return mView != nullptr ? mView->mapToScene(event->pos()) : QPointF();
}
