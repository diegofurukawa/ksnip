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

#include "KImageAnnotatorAdapterTests.h"

#include "src/gui/imageAnnotator/KImageAnnotatorAdapter.h"
#include "tests/utils/TestRunner.h"

namespace {

int minimumWidth(const KImageAnnotatorAdapter &annotator)
{
	QCoreApplication::processEvents();
	return annotator.widget()->minimumSizeHint().width();
}

void showWithImage(KImageAnnotatorAdapter &annotator)
{
	QPixmap pixmap(200, 100);
	pixmap.fill(Qt::red);
	annotator.addTab(pixmap, QLatin1String("1"), QString());
	annotator.widget()->show();
}

}

void KImageAnnotatorAdapterTests::MinimumWidth_Should_FitHalfOfFullHdScreen_When_AnnotatorIsShown()
{
	KImageAnnotatorAdapter annotator;
	showWithImage(annotator);

	QVERIFY2(minimumWidth(annotator) < 900, qPrintable(QString::number(minimumWidth(annotator))));
}

void KImageAnnotatorAdapterTests::MinimumWidth_Should_IncludeOnlyVisibleTool_When_ToolIsOpenedAndClosed()
{
	KImageAnnotatorAdapter annotator;
	showWithImage(annotator);
	auto annotatorWidth = minimumWidth(annotator);

	annotator.showCropper();
	auto cropperWidth = minimumWidth(annotator);
	annotator.showAnnotator();

	QVERIFY(cropperWidth > annotatorWidth);
	QCOMPARE(minimumWidth(annotator), annotatorWidth);
}

TEST_MAIN(KImageAnnotatorAdapterTests)
