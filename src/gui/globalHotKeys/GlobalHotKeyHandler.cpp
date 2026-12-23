/*
 * Copyright (C) 2019 Damir Porobic <damir.porobic@gmx.com>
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

#include "GlobalHotKeyHandler.h"

GlobalHotKeyHandler::GlobalHotKeyHandler(
		const QList<CaptureModes> &supportedCaptureModes,
		const QSharedPointer<IPlatformChecker> &platformChecker,
		const QSharedPointer<IConfig> &config) :
	mSupportedCaptureModes(supportedCaptureModes),
	mConfig(config),
	mPlatformChecker(platformChecker)
{
	connect(mConfig.data(), &IConfig::hotKeysChanged, this, &GlobalHotKeyHandler::setupHotKeys);

	// Saving the settings triggers one change per hotkey, the timer merges them into a single report
	mReportTimer.setSingleShot(true);
	mReportTimer.setInterval(0);
	connect(&mReportTimer, &QTimer::timeout, this, &GlobalHotKeyHandler::reportFailedHotKeys);

	setupHotKeys();
}

GlobalHotKeyHandler::~GlobalHotKeyHandler()
{
	removeHotKeys();
}

void GlobalHotKeyHandler::removeHotKeys()
{
	mGlobalHotKeys.clear();
}

void GlobalHotKeyHandler::setupHotKeys()
{
	removeHotKeys();
	mFailedHotKeys.clear();
	mReportTimer.start();
	if(mConfig->globalHotKeysEnabled()) {
		createHotKey(mConfig->rectAreaHotKey(), CaptureModes::RectArea);
		createHotKey(mConfig->lastRectAreaHotKey(), CaptureModes::LastRectArea);
		createHotKey(mConfig->fullScreenHotKey(), CaptureModes::FullScreen);
		createHotKey(mConfig->currentScreenHotKey(), CaptureModes::CurrentScreen);
		createHotKey(mConfig->activeWindowHotKey(), CaptureModes::ActiveWindow);
		createHotKey(mConfig->windowUnderCursorHotKey(), CaptureModes::WindowUnderCursor);
        createHotKey(mConfig->portalHotKey(), CaptureModes::Portal);

		if(!mConfig->repeatLastCaptureHotKey().isEmpty()) {
			auto hotKey = registerHotKey(mConfig->repeatLastCaptureHotKey());
			connect(hotKey.data(), &GlobalHotKey::pressed, this, &GlobalHotKeyHandler::repeatLastCaptureTriggered);
		}

		auto actions = mConfig->actions();
		for (const auto& action : actions) {
			createHotKey(action);
		}
	}
}

void GlobalHotKeyHandler::createHotKey(const QKeySequence &keySequence, CaptureModes captureMode)
{
	if(mSupportedCaptureModes.contains(captureMode) && !keySequence.isEmpty()) {
		auto hotKey = registerHotKey(keySequence);
		connect(hotKey.data(), &GlobalHotKey::pressed, [this, captureMode](){ emit captureTriggered(captureMode); });
	}
}

void GlobalHotKeyHandler::createHotKey(const Action &action)
{
	auto isGlobal = action.isGlobalShortcut();
	auto isShortcutSet = !action.shortcut().isEmpty();
	auto isPostProcessingOnlyAction = !action.isCaptureEnabled();
	auto isRequestedCaptureSupported = action.isCaptureEnabled() && mSupportedCaptureModes.contains(action.captureMode());
	if(isShortcutSet && isGlobal && (isPostProcessingOnlyAction || isRequestedCaptureSupported)) {
		auto hotKey = registerHotKey(action.shortcut());
		connect(hotKey.data(), &GlobalHotKey::pressed, [this, action](){ emit actionTriggered(action); });
	}
}

QSharedPointer<GlobalHotKey> GlobalHotKeyHandler::registerHotKey(const QKeySequence &keySequence)
{
	auto hotKey = QSharedPointer<GlobalHotKey>(new GlobalHotKey(QApplication::instance(), keySequence, mPlatformChecker));
	mGlobalHotKeys.append(hotKey);

	auto name = keySequence.toString(QKeySequence::NativeText);
	if(!hotKey->isRegistered() && !mFailedHotKeys.contains(name)) {
		mFailedHotKeys.append(name);
	}
	return hotKey;
}

void GlobalHotKeyHandler::reportFailedHotKeys()
{
	if(mFailedHotKeys == mReportedHotKeys) {
		return;
	}

	mReportedHotKeys = mFailedHotKeys;
	if(!mFailedHotKeys.isEmpty()) {
		emit registrationFailed(mFailedHotKeys);
	}
}

void GlobalHotKeyHandler::setEnabled(bool enabled)
{
	if(enabled) {
		setupHotKeys();
	} else {
		removeHotKeys();
	}
}
