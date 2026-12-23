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

#include "LastCapture.h"

LastCapture::LastCapture(CaptureModes captureMode, bool captureCursor, int delay) :
	mLast({ captureMode, captureCursor, delay }),
	mRequested(mLast),
	mIsRequested(false)
{
}

void LastCapture::requested(CaptureModes captureMode, bool captureCursor, int delay)
{
	mRequested = { captureMode, captureCursor, delay };
	mIsRequested = true;
}

void LastCapture::finished()
{
	if (mIsRequested) {
		mLast = mRequested;
		mIsRequested = false;
	}
}

void LastCapture::canceled()
{
	mIsRequested = false;
}

CaptureModes LastCapture::repeatMode(const QList<CaptureModes> &supportedCaptureModes, bool isLastRectAreaAvailable) const
{
	auto canRepeatArea = isLastRectAreaAvailable && supportedCaptureModes.contains(CaptureModes::LastRectArea);
	return mLast.captureMode == CaptureModes::RectArea && canRepeatArea ? CaptureModes::LastRectArea : mLast.captureMode;
}

bool LastCapture::captureCursor() const
{
	return mLast.captureCursor;
}

int LastCapture::delay() const
{
	return mLast.delay;
}
