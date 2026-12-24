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

#include "CaptureTabsTests.h"

#include "src/gui/captureHandler/MultiCaptureHandler.h"
#include "src/gui/captureHandler/CaptureTabStateHandler.h"
#include "src/common/dtos/CaptureFromFileDto.h"
#include "tests/mocks/gui/imageAnnotator/ImageAnnotatorMock.h"
#include "tests/mocks/gui/NotificationServiceMock.h"
#include "tests/mocks/gui/messageBoxService/MessageBoxServiceMock.h"
#include "tests/mocks/backend/config/ConfigMock.h"
#include "tests/mocks/backend/saver/ImageSaverMock.h"
#include "tests/mocks/backend/saver/SavePathProviderMock.h"
#include "tests/mocks/backend/recentImages/RecentImageServiceMock.h"
#include "tests/mocks/common/loader/IconLoaderMock.h"
#include "tests/utils/TestRunner.h"

namespace {

struct Fixture
{
	QWidget parent;
	testing::NiceMock<ImageAnnotatorMock> annotator;
	QSharedPointer<CaptureTabStateHandler> tabs{ new CaptureTabStateHandler };
	QSharedPointer<testing::NiceMock<ConfigMock>> config{ new testing::NiceMock<ConfigMock> };
	QSharedPointer<testing::NiceMock<MessageBoxServiceMock>> messageBox{ new testing::NiceMock<MessageBoxServiceMock> };
	QSharedPointer<testing::NiceMock<ImageSaverMock>> saver{ new testing::NiceMock<ImageSaverMock> };
	QSharedPointer<testing::NiceMock<SavePathProviderMock>> savePath{ new testing::NiceMock<SavePathProviderMock> };
	QSharedPointer<MultiCaptureHandler> handler;
	QStringList titles;

	explicit Fixture(const QList<bool> &savedStates)
	{
		ON_CALL(*config, promptSaveBeforeExit()).WillByDefault(testing::Return(true));
		ON_CALL(*savePath, savePath()).WillByDefault(testing::Return(QLatin1String("/tmp/same.png")));
		ON_CALL(*saver, save(testing::_, testing::_)).WillByDefault(testing::Return(true));
		ON_CALL(annotator, addTab(testing::_, testing::_, testing::_)).WillByDefault([this](const QPixmap &, const QString &title, const QString &) {
			titles.append(title);
			emit annotator.currentTabChanged(titles.count() - 1);
			return titles.count() - 1;
		});
		ON_CALL(annotator, removeTab(testing::_)).WillByDefault([this](int index) {
			titles.removeAt(index);
			emit annotator.currentTabChanged(titles.count() - 1);
		});

		handler = QSharedPointer<MultiCaptureHandler>(new MultiCaptureHandler(
				&annotator,
				QSharedPointer<INotificationService>(new testing::NiceMock<NotificationServiceMock>),
				tabs,
				config,
				nullptr,
				nullptr,
				nullptr,
				messageBox,
				QSharedPointer<IRecentImageService>(new testing::NiceMock<RecentImageServiceMock>),
				saver,
				savePath,
				QSharedPointer<IIconLoader>(new testing::NiceMock<IconLoaderMock>),
				nullptr,
				&parent));

		for (auto index = 0; index < savedStates.count(); ++index) {
			if (savedStates[index]) {
				handler->load(CaptureFromFileDto(QPixmap(), QString(QLatin1String("/tmp/file%1.png")).arg(index)));
			} else {
				handler->load(CaptureDto(QPixmap()));
			}
		}
	}
};

}

void CaptureTabsTests::CanClose_Should_NotAsk_When_NothingUnsaved()
{
	Fixture fixture({ true, true });
	EXPECT_CALL(*fixture.messageBox, saveDiscardCancel(testing::_, testing::_, testing::_, testing::_)).Times(0);
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, testing::_)).Times(0);

	QVERIFY(fixture.handler->canClose());
	QCOMPARE(fixture.tabs->count(), 0);
}

void CaptureTabsTests::CanClose_Should_AskOnce_When_OneUnsaved()
{
	Fixture fixture({ true, false });
	EXPECT_CALL(*fixture.messageBox, saveDiscardCancel(testing::_, testing::_, testing::_, testing::_)).Times(1).WillOnce(testing::Return(MessageBoxResponse::No));
	EXPECT_CALL(*fixture.saver, save(testing::_, testing::_)).Times(0);

	QVERIFY(fixture.handler->canClose());
	QCOMPARE(fixture.tabs->count(), 0);
}

void CaptureTabsTests::CanClose_Should_AskOnceAndDiscardAll_When_SeveralUnsaved_And_No()
{
	Fixture fixture({ false, true, false, false });
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, testing::_)).Times(1).WillOnce(testing::Return(MessageBoxResponse::No));
	EXPECT_CALL(*fixture.saver, save(testing::_, testing::_)).Times(0);

	QVERIFY(fixture.handler->canClose());
	QCOMPARE(fixture.tabs->count(), 0);
}

void CaptureTabsTests::CanClose_Should_KeepAllTabs_When_Canceled()
{
	Fixture fixture({ false, false });
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, testing::_)).Times(1).WillOnce(testing::Return(MessageBoxResponse::Cancel));
	EXPECT_CALL(*fixture.saver, save(testing::_, testing::_)).Times(0);

	QVERIFY(!fixture.handler->canClose());
	QCOMPARE(fixture.tabs->count(), 2);
}

void CaptureTabsTests::CanClose_Should_SaveAllToDifferentPaths_When_Yes()
{
	Fixture fixture({ false, true, false });
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, testing::_)).Times(1).WillOnce(testing::Return(MessageBoxResponse::Yes));
	EXPECT_CALL(*fixture.saver, save(testing::_, QString(QLatin1String("/tmp/same.png")))).WillOnce(testing::Return(true));
	EXPECT_CALL(*fixture.saver, save(testing::_, QString(QLatin1String("/tmp/same(2).png")))).WillOnce(testing::Return(true));

	QVERIFY(fixture.handler->canClose());
	QCOMPARE(fixture.tabs->count(), 0);
}

void CaptureTabsTests::CanClose_Should_KeepAllTabs_When_SavingFails()
{
	Fixture fixture({ false, false });
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, testing::_)).Times(1).WillOnce(testing::Return(MessageBoxResponse::Yes));
	EXPECT_CALL(*fixture.saver, save(testing::_, testing::_)).WillOnce(testing::Return(true)).WillOnce(testing::Return(false));

	QVERIFY(!fixture.handler->canClose());
	QCOMPARE(fixture.tabs->count(), 2);
}

void CaptureTabsTests::CanClose_Should_NotAsk_When_PromptDisabled()
{
	Fixture fixture({ false, false });
	ON_CALL(*fixture.config, promptSaveBeforeExit()).WillByDefault(testing::Return(false));
	EXPECT_CALL(*fixture.messageBox, saveDiscardCancel(testing::_, testing::_, testing::_, testing::_)).Times(0);
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, testing::_)).Times(0);

	QVERIFY(fixture.handler->canClose());
	QCOMPARE(fixture.tabs->count(), 0);
}

void CaptureTabsTests::CloseSavedTabs_Should_KeepOnlyUnsavedTabs()
{
	Fixture fixture({ true, false, true, true, false });
	auto expected = QStringList{ fixture.titles[1], fixture.titles[4] };

	fixture.handler->closeSavedTabs();

	QCOMPARE(fixture.titles, expected);
	QCOMPARE(fixture.tabs->count(), 2);
	QVERIFY(!fixture.tabs->isSaved(0));
	QVERIFY(!fixture.tabs->isSaved(1));
}

void CaptureTabsTests::CloseAllTabs_Should_AskOnceAndDiscard_When_No()
{
	Fixture fixture({ false, true, false });
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, 2)).Times(1).WillOnce(testing::Return(MessageBoxResponse::No));
	EXPECT_CALL(*fixture.saver, save(testing::_, testing::_)).Times(0);

	fixture.handler->closeAllTabs();

	QCOMPARE(fixture.tabs->count(), 0);
}

void CaptureTabsTests::CloseAllTabs_Should_SaveAll_When_Yes()
{
	Fixture fixture({ false, true, false });
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, testing::_)).Times(1).WillOnce(testing::Return(MessageBoxResponse::Yes));
	EXPECT_CALL(*fixture.saver, save(testing::_, testing::_)).Times(2).WillRepeatedly(testing::Return(true));

	fixture.handler->closeAllTabs();

	QCOMPARE(fixture.tabs->count(), 0);
}

void CaptureTabsTests::CloseAllTabs_Should_KeepAllTabs_When_Canceled()
{
	Fixture fixture({ false, true, false });
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, testing::_)).Times(1).WillOnce(testing::Return(MessageBoxResponse::Cancel));

	fixture.handler->closeAllTabs();

	QCOMPARE(fixture.tabs->count(), 3);
}

void CaptureTabsTests::CloseAllTabs_Should_KeepAllTabs_When_SavingFails()
{
	Fixture fixture({ false, true, false });
	EXPECT_CALL(*fixture.messageBox, saveAllDiscardAllCancel(testing::_, testing::_, testing::_, testing::_)).Times(1).WillOnce(testing::Return(MessageBoxResponse::Yes));
	EXPECT_CALL(*fixture.saver, save(testing::_, testing::_)).WillOnce(testing::Return(true)).WillOnce(testing::Return(false));

	fixture.handler->closeAllTabs();

	QCOMPARE(fixture.tabs->count(), 3);
}

void CaptureTabsTests::CloseTab_Should_CloseOnlyThatTab_When_No()
{
	Fixture fixture({ false, false, false });
	auto expected = QStringList{ fixture.titles[0], fixture.titles[2] };
	EXPECT_CALL(*fixture.messageBox, saveDiscardCancel(testing::_, testing::_, testing::_, 3)).Times(1).WillOnce(testing::Return(MessageBoxResponse::No));

	emit fixture.annotator.tabCloseRequested(1);

	QCOMPARE(fixture.titles, expected);
}

void CaptureTabsTests::CloseTab_Should_CloseAllUnsavedTabs_When_NoToAll()
{
	Fixture fixture({ false, true, false, false, true });
	auto expected = QStringList{ fixture.titles[1], fixture.titles[4] };
	EXPECT_CALL(*fixture.messageBox, saveDiscardCancel(testing::_, testing::_, testing::_, 3)).Times(1).WillOnce(testing::Return(MessageBoxResponse::NoToAll));
	EXPECT_CALL(*fixture.saver, save(testing::_, testing::_)).Times(0);

	emit fixture.annotator.tabCloseRequested(2);

	QCOMPARE(fixture.titles, expected);
	QVERIFY(fixture.tabs->isSaved(0));
	QVERIFY(fixture.tabs->isSaved(1));
}

void CaptureTabsTests::CloseTab_Should_KeepAllTabs_When_Canceled()
{
	Fixture fixture({ false, false });
	EXPECT_CALL(*fixture.messageBox, saveDiscardCancel(testing::_, testing::_, testing::_, testing::_)).Times(1).WillOnce(testing::Return(MessageBoxResponse::Cancel));

	emit fixture.annotator.tabCloseRequested(0);

	QCOMPARE(fixture.tabs->count(), 2);
}

void CaptureTabsTests::DuplicateTab_Should_AddUnsavedTabWithoutPath()
{
	Fixture fixture({ true });

	fixture.handler->duplicateTab();

	QCOMPARE(fixture.tabs->count(), 2);
	QVERIFY(fixture.tabs->isSaved(0));
	QVERIFY(!fixture.tabs->isSaved(1));
	QVERIFY(fixture.tabs->path(1).isEmpty());
}

void CaptureTabsTests::DuplicateTab_Should_DoNothing_When_NoTabs()
{
	Fixture fixture({});

	fixture.handler->duplicateTab();

	QCOMPARE(fixture.tabs->count(), 0);
}

TEST_MAIN(CaptureTabsTests)
