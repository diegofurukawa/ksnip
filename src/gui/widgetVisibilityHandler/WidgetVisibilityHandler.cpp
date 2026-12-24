/*
 * Copyright (C) 2020 Damir Porobic <damir.porobic@gmx.com>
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

#include "WidgetVisibilityHandler.h"

WidgetVisibilityHandler::WidgetVisibilityHandler(QWidget *widget) :
	mWidget(widget),
	mSelectedWindowState(Qt::WindowActive),
	mWindowStateChangeLock(false),
	mIsMinimized(false),
	mIsHidden(false)
{

}

void WidgetVisibilityHandler::hide()
{
	mRestoreTimer.invalidate();
	mWidget->hide();

	if(!mWindowStateChangeLock) {
		mIsHidden = true;
	}
}

void WidgetVisibilityHandler::makeInvisible()
{
	mRestoreTimer.invalidate();
	mWindowStateChangeLock = true;
	setVisible(false);
#if !defined(__APPLE__)
	// On macOS minimizing is asynchronous and the minimize notification can arrive after the
	// window has already been restored, which then hides the restored window (e.g. through the
	// minimize to tray handling). The zero opacity set above is enough to hide it there.
	if (mWidget->isVisible() && !mWidget->isMinimized()) { // Otherwise it is already out of sight and would be mapped again
		mWidget->showMinimized();
	}
#endif
}

void WidgetVisibilityHandler::show()
{
	showWidget();
}

void WidgetVisibilityHandler::minimize()
{
	mRestoreTimer.invalidate();
	mWindowStateChangeLock = true;
	mIsMinimized = true;
	mWidget->showMinimized();
}

void WidgetVisibilityHandler::restoreState()
{
	setVisible(true);

	if(!mIsMinimized && !mIsHidden) {
		showWidget();
		mIsHidden = false;
	} else if(!mIsMinimized && mIsHidden){
		hide();
	} else {
		mWidget->setWindowState(Qt::WindowMinimized);
		mIsHidden = false;
	}

	mWindowStateChangeLock = false;
}

void WidgetVisibilityHandler::enforceVisible()
{
	mRestoreTimer.start();
	setVisible(true);
	showWidget();
	mIsHidden = false;
	mWindowStateChangeLock = false;
}

bool WidgetVisibilityHandler::isMaximized()
{
	return mSelectedWindowState == Qt::WindowMaximized;
}

void WidgetVisibilityHandler::updateState()
{
	if(!mWindowStateChangeLock) {
		if(mWidget->isMaximized()) {
			mSelectedWindowState = Qt::WindowMaximized;
		} else if(mWidget->isActiveWindow()){
			mSelectedWindowState = Qt::WindowActive;
		}

		mIsMinimized = mWidget->isMinimized();
	}
}

bool WidgetVisibilityHandler::isRestoring() const
{
	// The window manager reports state changes asynchronously, the notification that the window was
	// minimized for the capture can arrive after the window was already brought back.
	const auto maxNotificationDelayInMs = 500;
	return mRestoreTimer.isValid() && !mRestoreTimer.hasExpired(maxNotificationDelayInMs);
}

void WidgetVisibilityHandler::setVisible(bool isVisible)
{
	if(isVisible) {
		mWidget->setWindowOpacity(1.0);
	} else {
		mWidget->setWindowOpacity(0.0);
	}
}

void WidgetVisibilityHandler::showWidget()
{
	mWidget->setWindowState(getSelectedWindowState());
	mWidget->show();
	mWidget->raise();
	mWidget->activateWindow();
}

Qt::WindowState WidgetVisibilityHandler::getSelectedWindowState() const
{
	return mSelectedWindowState;
}
