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

#include "SavePathTests.h"

#include "src/backend/saver/BatchSavePathProvider.h"
#include "src/backend/saver/SavePathProvider.h"
#include "src/backend/saver/WildcardResolver.h"
#include "tests/mocks/backend/config/ConfigMock.h"
#include "tests/utils/TestRunner.h"

void SavePathTests::ReplaceRandomWildcards_Should_ReplaceEachWildcard()
{
	auto result = WildcardResolver::replaceRandomWildcards(QLatin1String("shot-@@@@@@@@.x"));

	QVERIFY(QRegularExpression(QLatin1String("^shot-[0-9a-zA-Z]{8}\\.x$")).match(result).hasMatch());
	QVERIFY(result != WildcardResolver::replaceRandomWildcards(QLatin1String("shot-@@@@@@@@.x")));
}

void SavePathTests::SavePath_Should_ReplaceRandomWildcardsOnlyInFilename()
{
	auto configMock = QSharedPointer<ConfigMock>(new ConfigMock);
	EXPECT_CALL(*configMock, overwriteFile()).WillRepeatedly(testing::Return(true));
	EXPECT_CALL(*configMock, saveDirectory()).WillRepeatedly(testing::Return(QLatin1String("/no.where/a@b/")));
	EXPECT_CALL(*configMock, saveFormat()).WillRepeatedly(testing::Return(QLatin1String("png")));
	EXPECT_CALL(*configMock, saveFilename()).WillRepeatedly(testing::Return(QLatin1String("x@")));

	auto path = SavePathProvider(configMock).savePath();

	QVERIFY(QRegularExpression(QLatin1String("^/no\\.where/a@b/x[0-9a-zA-Z]\\.png$")).match(path).hasMatch());
}

void SavePathTests::BatchSavePath_Should_NeverReturnSamePathTwice()
{
	auto configMock = QSharedPointer<ConfigMock>(new ConfigMock);
	EXPECT_CALL(*configMock, overwriteFile()).WillRepeatedly(testing::Return(true));
	EXPECT_CALL(*configMock, saveDirectory()).WillRepeatedly(testing::Return(QLatin1String("/no.where/a@b/")));
	EXPECT_CALL(*configMock, saveFormat()).WillRepeatedly(testing::Return(QLatin1String("png")));
	EXPECT_CALL(*configMock, saveFilename()).WillRepeatedly(testing::Return(QLatin1String("same")));

	BatchSavePathProvider provider(QSharedPointer<ISavePathProvider>(new SavePathProvider(configMock)));

	QCOMPARE(provider.savePath(), QString(QLatin1String("/no.where/a@b/same.png")));
	QCOMPARE(provider.savePath(), QString(QLatin1String("/no.where/a@b/same(2).png")));
	QCOMPARE(provider.savePath(), QString(QLatin1String("/no.where/a@b/same(3).png")));
}

TEST_MAIN(SavePathTests)
