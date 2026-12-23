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

#ifndef KSNIP_LASTCAPTURE_H
#define KSNIP_LASTCAPTURE_H

#include <QList>

#include "src/common/enum/CaptureModes.h"

/*
 * Remembers the parameters of the last capture that was actually taken, so that it can be repeated.
 */
class LastCapture
{
public:
	LastCapture(CaptureModes captureMode, bool captureCursor, int delay);
	~LastCapture() = default;

	void requested(CaptureModes captureMode, bool captureCursor, int delay);
	void finished();
	void canceled();

	CaptureModes repeatMode(const QList<CaptureModes> &supportedCaptureModes, bool isLastRectAreaAvailable) const;
	bool captureCursor() const;
	int delay() const;

private:
	struct Parameters
	{
		CaptureModes captureMode;
		bool captureCursor;
		int delay;
	};

	Parameters mLast;
	Parameters mRequested;
	bool mIsRequested;
};

#endif //KSNIP_LASTCAPTURE_H
