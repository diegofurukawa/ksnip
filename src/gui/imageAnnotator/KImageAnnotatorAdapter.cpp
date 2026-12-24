/*
 * Copyright (C) 2020 Damir Porobic <damir.porobic@gmx.com>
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

#include "KImageAnnotatorAdapter.h"

#include <QStackedWidget>

KImageAnnotatorAdapter::KImageAnnotatorAdapter() :
	mKImageAnnotator(new KImageAnnotator),
	mAreaSelector(new ImageAreaSelector(mKImageAnnotator)),
	mCanvasColor(Qt::white)
{
	connect(mKImageAnnotator, &KImageAnnotator::imageChanged, this, &KImageAnnotatorAdapter::imageChanged);
	connect(mKImageAnnotator, &KImageAnnotator::currentTabChanged, this, &KImageAnnotatorAdapter::currentTabChanged);
	connect(mKImageAnnotator, &KImageAnnotator::tabCloseRequested, this, &KImageAnnotatorAdapter::tabCloseRequested);
	connect(mKImageAnnotator, &KImageAnnotator::tabMoved, this, &KImageAnnotatorAdapter::tabMoved);
	connect(mKImageAnnotator, &KImageAnnotator::tabContextMenuOpened, this, &KImageAnnotatorAdapter::tabContextMenuOpened);
	connect(mAreaSelector, &ImageAreaSelector::selectionChanged, this, &KImageAnnotatorAdapter::selectionChanged);

	ignoreSizeOfHiddenPages();
}

KImageAnnotatorAdapter::~KImageAnnotatorAdapter()
{
	delete mAreaSelector;
	delete mKImageAnnotator;
}

QImage KImageAnnotatorAdapter::image() const
{
	return mKImageAnnotator->image();
}

QImage KImageAnnotatorAdapter::imageAt(int index) const
{
	return mKImageAnnotator->imageAt(index);
}

QAction *KImageAnnotatorAdapter::undoAction()
{
	return mKImageAnnotator->undoAction();
}

QAction *KImageAnnotatorAdapter::redoAction()
{
	return mKImageAnnotator->redoAction();
}

QSize KImageAnnotatorAdapter::sizeHint() const
{
	return mKImageAnnotator->sizeHint();
}

void KImageAnnotatorAdapter::showAnnotator()
{
	mKImageAnnotator->showAnnotator();
}

void KImageAnnotatorAdapter::showCropper()
{
	mKImageAnnotator->showCropper();
}

void KImageAnnotatorAdapter::showScaler()
{
	mKImageAnnotator->showScaler();
}

void KImageAnnotatorAdapter::setSettingsCollapsed(bool isCollapsed)
{
	mKImageAnnotator->setSettingsCollapsed(isCollapsed);
}

void KImageAnnotatorAdapter::hide()
{
	mKImageAnnotator->hide();
}

void KImageAnnotatorAdapter::close()
{
	mKImageAnnotator->close();
}

bool KImageAnnotatorAdapter::isVisible() const
{
	return mKImageAnnotator->isVisible();
}

QWidget *KImageAnnotatorAdapter::widget() const
{
	return mKImageAnnotator;
}

void KImageAnnotatorAdapter::loadImage(const QPixmap &pixmap)
{
	mKImageAnnotator->loadImage(pixmap);
}

int KImageAnnotatorAdapter::addTab(const QPixmap &pixmap, const QString &title, const QString &toolTip)
{
	return mKImageAnnotator->addTab(pixmap, title, toolTip);
}

void KImageAnnotatorAdapter::updateTabInfo(int index, const QString &title, const QString &toolTip)
{
	mKImageAnnotator->updateTabInfo(index, title, toolTip);
}

void KImageAnnotatorAdapter::insertImageItem(const QPointF &position, const QPixmap &pixmap)
{
	mKImageAnnotator->insertImageItem(position, pixmap);
}

void KImageAnnotatorAdapter::setSmoothPathEnabled(bool enabled)
{
	mKImageAnnotator->setSmoothPathEnabled(enabled);
}

void KImageAnnotatorAdapter::setSaveToolSelection(bool enabled)
{
	mKImageAnnotator->setSaveToolSelection(enabled);
}

void KImageAnnotatorAdapter::setSmoothFactor(int factor)
{
	mKImageAnnotator->setSmoothFactor(factor);
}

void KImageAnnotatorAdapter::setSwitchToSelectToolAfterDrawingItem(bool enabled)
{
	mKImageAnnotator->setSwitchToSelectToolAfterDrawingItem(enabled);
}

void KImageAnnotatorAdapter::setSelectItemAfterDrawing(bool enabled)
{
	mKImageAnnotator->setSelectItemAfterDrawing(enabled);
}

void KImageAnnotatorAdapter::setNumberToolSeedChangeUpdatesAllItems(bool enabled)
{
	mKImageAnnotator->setNumberToolSeedChangeUpdatesAllItems(enabled);
}

void KImageAnnotatorAdapter::setTabBarAutoHide(bool enabled)
{
	mKImageAnnotator->setTabBarAutoHide(enabled);
}

void KImageAnnotatorAdapter::removeTab(int index)
{
	mKImageAnnotator->removeTab(index);
}

void KImageAnnotatorAdapter::setStickers(const QStringList &stickerPaths, bool keepDefault)
{
	mKImageAnnotator->setStickers(stickerPaths, keepDefault);
}

void KImageAnnotatorAdapter::addTabContextMenuActions(const QList<QAction *> &actions)
{
	mKImageAnnotator->addTabContextMenuActions(actions);
}

void KImageAnnotatorAdapter::showCanvasModifier()
{
	mKImageAnnotator->showCanvasModifier();
}

void KImageAnnotatorAdapter::showRotator()
{
	mKImageAnnotator->showRotator();
}

void KImageAnnotatorAdapter::showCutter()
{
	mKImageAnnotator->showCutter();
}

void KImageAnnotatorAdapter::setCanvasColor(const QColor &color)
{
	mCanvasColor = color;
	mKImageAnnotator->setCanvasColor(color);
}

void KImageAnnotatorAdapter::setControlsWidgetVisible(bool isVisible)
{
	mKImageAnnotator->setControlsWidgetVisible(isVisible);
}

bool KImageAnnotatorAdapter::hasSelection() const
{
	return mAreaSelector->hasSelection();
}

QImage KImageAnnotatorAdapter::selectedImage() const
{
	auto image = mKImageAnnotator->image(); // Removes also the handles of the selected annotations
	return mAreaSelector->isEverythingSelected() ? image : mAreaSelector->selectedImage(mCanvasColor);
}

void KImageAnnotatorAdapter::selectAll()
{
	mAreaSelector->selectAll();
}

void KImageAnnotatorAdapter::startAreaSelection()
{
	mAreaSelector->startAreaSelection();
}

void KImageAnnotatorAdapter::eraseSelection()
{
	if (!hasSelection()) {
		return;
	}

	auto rect = mAreaSelector->selectedRect();
	auto color = mCanvasColor.alpha() == 0 ? QColor(Qt::white) : mCanvasColor;
	color.setAlpha(255); // The erased content would be visible through a transparent color
	QPixmap pixmap(rect.size().toSize());
	pixmap.fill(color);

	// kImageAnnotator can't change the pixels of the image, covering them can be undone like any annotation
	mAreaSelector->insertWithoutShadow([&]() { mKImageAnnotator->insertImageItem(rect.topLeft(), pixmap); });
	mAreaSelector->clear();
}

void KImageAnnotatorAdapter::ignoreSizeOfHiddenPages()
{
	// The annotator, crop, scale and other tools are pages of one stacked widget, which is by default at
	// least as large as its largest page. That made the window too wide to be tiled to half of the screen.
	for (auto pages : mKImageAnnotator->findChildren<QStackedWidget *>()) {
		if (pages->parentWidget() != mKImageAnnotator) {
			continue; // For example the pages of the tabs
		}

		QList<QSizePolicy> policies;
		for (auto index = 0; index < pages->count(); ++index) {
			policies.append(pages->widget(index)->sizePolicy());
		}

		auto update = [pages, policies](int currentIndex) {
			if (pages->count() != policies.count()) {
				return; // The pages are removed one by one when the annotator is destroyed
			}

			for (auto index = 0; index < policies.count(); ++index) {
				auto ignored = QSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
				pages->widget(index)->setSizePolicy(index == currentIndex ? policies[index] : ignored);
			}
		};
		connect(pages, &QStackedWidget::currentChanged, this, update);
		update(pages->currentIndex());
	}
}
