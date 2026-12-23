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

#ifndef KSNIP_LASTCAPTURETESTS_H
#define KSNIP_LASTCAPTURETESTS_H

#include <QtTest>

class LastCaptureTests : public QObject
{
	Q_OBJECT
private slots:
	void RepeatMode_Should_ReturnLastRectArea_When_RectAreaWasCaptured();
	void RepeatMode_Should_ReturnRectArea_When_LastRectAreaNotAvailable();
	void RepeatMode_Should_ReturnSameMode_When_NotRectArea();
	void RepeatMode_Should_IgnoreCanceledCapture();
};

#endif //KSNIP_LASTCAPTURETESTS_H
