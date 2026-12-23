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

#include "BatchSavePathProvider.h"

BatchSavePathProvider::BatchSavePathProvider(const QSharedPointer<ISavePathProvider> &savePathProvider) :
	mSavePathProvider(savePathProvider)
{
}

QString BatchSavePathProvider::savePath() const
{
	return makeUnique(mSavePathProvider->savePath());
}

QString BatchSavePathProvider::savePathWithFormat(const QString &format) const
{
	return makeUnique(mSavePathProvider->savePathWithFormat(format));
}

QString BatchSavePathProvider::saveDirectory() const
{
	return mSavePathProvider->saveDirectory();
}

QString BatchSavePathProvider::makeUnique(const QString &path) const
{
	auto formatIndex = path.lastIndexOf(QLatin1Char('.'));
	auto hasFormat = formatIndex > path.lastIndexOf(QLatin1Char('/'));
	auto base = hasFormat ? path.left(formatIndex) : path;
	auto format = hasFormat ? path.mid(formatIndex) : QString();

	auto uniquePath = path;
	for (auto i = 2; mProvidedPaths.contains(uniquePath); ++i) {
		uniquePath = base + QLatin1Char('(') + QString::number(i) + QLatin1Char(')') + format;
	}
	mProvidedPaths.append(uniquePath);
	return uniquePath;
}
