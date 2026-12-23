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

#ifndef KSNIP_BATCHSAVEPATHPROVIDER_H
#define KSNIP_BATCHSAVEPATHPROVIDER_H

#include <QSharedPointer>
#include <QStringList>

#include "ISavePathProvider.h"

/*
 * Used when saving several captures at once. When overwriting of files is enabled, captures saved
 * within the same second would get the same path and replace each other, this provider prevents that.
 */
class BatchSavePathProvider : public ISavePathProvider
{
public:
	explicit BatchSavePathProvider(const QSharedPointer<ISavePathProvider> &savePathProvider);
	~BatchSavePathProvider() = default;
	QString savePath() const override;
	QString savePathWithFormat(const QString &format) const override;
	QString saveDirectory() const override;

private:
	QSharedPointer<ISavePathProvider> mSavePathProvider;
	mutable QStringList mProvidedPaths;

	QString makeUnique(const QString &path) const;
};

#endif //KSNIP_BATCHSAVEPATHPROVIDER_H
