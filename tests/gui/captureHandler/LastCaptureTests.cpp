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

#include "LastCaptureTests.h"

#include "src/gui/captureHandler/LastCapture.h"
#include "tests/utils/TestRunner.h"

void LastCaptureTests::RepeatMode_Should_ReturnLastRectArea_When_RectAreaWasCaptured()
{
	LastCapture lastCapture(CaptureModes::FullScreen, false, 0);
	lastCapture.requested(CaptureModes::RectArea, true, 500);
	lastCapture.finished();

	QCOMPARE(lastCapture.repeatMode({ CaptureModes::RectArea, CaptureModes::LastRectArea }, true), CaptureModes::LastRectArea);
	QCOMPARE(lastCapture.captureCursor(), true);
	QCOMPARE(lastCapture.delay(), 500);
}

void LastCaptureTests::RepeatMode_Should_ReturnRectArea_When_LastRectAreaNotAvailable()
{
	LastCapture lastCapture(CaptureModes::RectArea, false, 0);

	QCOMPARE(lastCapture.repeatMode({ CaptureModes::RectArea }, true), CaptureModes::RectArea);
	QCOMPARE(lastCapture.repeatMode({ CaptureModes::RectArea, CaptureModes::LastRectArea }, false), CaptureModes::RectArea);
}

void LastCaptureTests::RepeatMode_Should_ReturnSameMode_When_NotRectArea()
{
	for (auto mode : { CaptureModes::LastRectArea, CaptureModes::FullScreen, CaptureModes::CurrentScreen,
			CaptureModes::ActiveWindow, CaptureModes::WindowUnderCursor, CaptureModes::Portal }) {
		LastCapture lastCapture(CaptureModes::RectArea, false, 0);
		lastCapture.requested(mode, false, 0);
		lastCapture.finished();

		QCOMPARE(lastCapture.repeatMode({ CaptureModes::LastRectArea, mode }, true), mode);
	}
}

void LastCaptureTests::RepeatMode_Should_IgnoreCanceledCapture()
{
	LastCapture lastCapture(CaptureModes::FullScreen, false, 0);
	lastCapture.requested(CaptureModes::ActiveWindow, true, 100);
	lastCapture.canceled();
	lastCapture.finished();

	QCOMPARE(lastCapture.repeatMode({}, false), CaptureModes::FullScreen);
	QCOMPARE(lastCapture.delay(), 0);
}

TEST_MAIN(LastCaptureTests)
