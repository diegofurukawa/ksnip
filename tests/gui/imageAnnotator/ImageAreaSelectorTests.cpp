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

#include "ImageAreaSelectorTests.h"

#include <QAction>
#include <QGraphicsView>
#include <QTabWidget>

#include "src/gui/imageAnnotator/KImageAnnotatorAdapter.h"
#include "tests/utils/TestRunner.h"

namespace {

// The left half is red and the right half is blue
QPixmap testImage()
{
	QPixmap pixmap(200, 100);
	pixmap.fill(Qt::red);
	QPainter painter(&pixmap);
	painter.fillRect(100, 0, 100, 100, Qt::blue);
	return pixmap;
}

struct AnnotatorFixture
{
	KImageAnnotatorAdapter annotator;

	AnnotatorFixture()
	{
		annotator.addTab(testImage(), QLatin1String("1"), QString());
		annotator.widget()->resize(900, 700);
		annotator.widget()->show();
		QCoreApplication::processEvents();
	}

	void selectArea(const QPointF &from, const QPointF &to)
	{
		annotator.startAreaSelection();
		auto selector = annotator.widget()->findChild<ImageAreaSelector *>();
		auto view = annotator.widget()->findChild<QTabWidget *>()->currentWidget()->findChild<QGraphicsView *>();
		QTest::mousePress(selector, Qt::LeftButton, Qt::NoModifier, view->mapFromScene(from));
		QMouseEvent move(QEvent::MouseMove, view->mapFromScene(to), Qt::NoButton, Qt::LeftButton, Qt::NoModifier);
		QCoreApplication::sendEvent(selector, &move);
		QTest::mouseRelease(selector, Qt::LeftButton, Qt::NoModifier, view->mapFromScene(to));
	}
};

}

void ImageAreaSelectorTests::SelectAll_Should_SelectWholeImage()
{
	AnnotatorFixture fixture;
	QSignalSpy spy(&fixture.annotator, &IImageAnnotator::selectionChanged);

	fixture.annotator.selectAll();

	QVERIFY(fixture.annotator.hasSelection());
	QCOMPARE(fixture.annotator.selectedImage().size(), QSize(200, 100));
	QCOMPARE(spy.count(), 1);
}

void ImageAreaSelectorTests::SelectAll_Should_DoNothing_When_NoImage()
{
	KImageAnnotatorAdapter annotator;

	annotator.selectAll();
	annotator.startAreaSelection();
	annotator.eraseSelection();

	QVERIFY(!annotator.hasSelection());
}

void ImageAreaSelectorTests::AreaSelection_Should_BeLimitedToImage()
{
	AnnotatorFixture fixture;

	fixture.selectArea(QPointF(150, 50), QPointF(260, 160));

	QCOMPARE(fixture.annotator.selectedImage().size(), QSize(50, 50));
}

void ImageAreaSelectorTests::SelectedImage_Should_ContainOnlySelectedArea()
{
	AnnotatorFixture fixture;

	fixture.selectArea(QPointF(90, 10), QPointF(110, 40));
	auto image = fixture.annotator.selectedImage();

	QCOMPARE(image.size(), QSize(20, 30));
	QCOMPARE(image.pixelColor(2, 15), QColor(Qt::red));
	QCOMPARE(image.pixelColor(17, 15), QColor(Qt::blue));
}

void ImageAreaSelectorTests::EraseSelection_Should_FillAreaAndBeUndoable()
{
	AnnotatorFixture fixture;
	fixture.annotator.setCanvasColor(Qt::green);

	fixture.selectArea(QPointF(20, 20), QPointF(60, 60));
	fixture.annotator.eraseSelection();

	auto image = fixture.annotator.image();
	QVERIFY(!fixture.annotator.hasSelection());
	QCOMPARE(image.size(), QSize(200, 100));
	QCOMPARE(image.pixelColor(20, 20), QColor(Qt::green));
	QCOMPARE(image.pixelColor(59, 59), QColor(Qt::green));
	QCOMPARE(image.pixelColor(19, 19), QColor(Qt::red));
	QCOMPARE(image.pixelColor(62, 62), QColor(Qt::red));

	fixture.annotator.undoAction()->trigger();
	QCOMPARE(fixture.annotator.image().pixelColor(40, 40), QColor(Qt::red));
}

void ImageAreaSelectorTests::Selection_Should_BeCleared_When_CropperIsShown()
{
	AnnotatorFixture fixture;
	fixture.annotator.selectAll();

	fixture.annotator.showCropper();

	QVERIFY(!fixture.annotator.hasSelection());
}

TEST_MAIN(ImageAreaSelectorTests)
