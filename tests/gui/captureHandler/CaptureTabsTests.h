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

#ifndef KSNIP_CAPTURETABSTESTS_H
#define KSNIP_CAPTURETABSTESTS_H

#include <QtTest>

class CaptureTabsTests : public QObject
{
	Q_OBJECT
private slots:
	void CanClose_Should_NotAsk_When_NothingUnsaved();
	void CanClose_Should_AskOnce_When_OneUnsaved();
	void CanClose_Should_AskOnceAndDiscardAll_When_SeveralUnsaved_And_No();
	void CanClose_Should_KeepAllTabs_When_Canceled();
	void CanClose_Should_SaveAllToDifferentPaths_When_Yes();
	void CanClose_Should_KeepAllTabs_When_SavingFails();
	void CanClose_Should_NotAsk_When_PromptDisabled();
	void CloseSavedTabs_Should_KeepOnlyUnsavedTabs();
	void CloseAllTabs_Should_AskOnceAndDiscard_When_No();
	void CloseAllTabs_Should_SaveAll_When_Yes();
	void CloseAllTabs_Should_KeepAllTabs_When_Canceled();
	void CloseAllTabs_Should_KeepAllTabs_When_SavingFails();
	void CloseTab_Should_CloseOnlyThatTab_When_No();
	void CloseTab_Should_CloseAllUnsavedTabs_When_NoToAll();
	void CloseTab_Should_KeepAllTabs_When_Canceled();
	void DuplicateTab_Should_AddUnsavedTabWithoutPath();
	void DuplicateTab_Should_DoNothing_When_NoTabs();
};

#endif //KSNIP_CAPTURETABSTESTS_H
