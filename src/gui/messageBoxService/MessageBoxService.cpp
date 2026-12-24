/*
 * Copyright (C) 2018 Damir Porobic <damir.porobic@gmx.com>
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

#include "MessageBoxService.h"

#include <QApplication>
#include <QMainWindow>
#include <QPushButton>
#include <QStyle>

#include "src/common/helper/PopTheme.h"

bool MessageBoxService::yesNo(const QString &title, const QString &question)
{
	return ask(QMessageBox::Question, title, question, QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes;
}

MessageBoxResponse MessageBoxService::saveDiscardCancel(const QString &title, const QString &question, const QString &info, int unsavedCount)
{
	auto discardAllText = unsavedCount > 1 ? tr("Discard All (%1)").arg(unsavedCount) : QString();
	return askToSave(title, question, info, tr("Save"), tr("Discard"), discardAllText);
}

MessageBoxResponse MessageBoxService::saveAllDiscardAllCancel(const QString &title, const QString &question, const QString &info, int unsavedCount)
{
	return askToSave(title, question, info, tr("Save All"), tr("Discard All (%1)").arg(unsavedCount), QString());
}

void MessageBoxService::ok(const QString &title, const QString &info)
{
	ask(QMessageBox::Warning, title, info, QMessageBox::Ok);
}

bool MessageBoxService::okCancel(const QString &title, const QString &info)
{
	return ask(QMessageBox::Question, title, info, QMessageBox::Ok | QMessageBox::Cancel) == QMessageBox::Ok;
}

QWidget *MessageBoxService::parentWindow()
{
	if (QApplication::activeWindow() != nullptr) {
		return QApplication::activeWindow();
	}

	for (auto widget : QApplication::topLevelWidgets()) {
		if (widget->isVisible() && !widget->isMinimized() && qobject_cast<QMainWindow *>(widget) != nullptr) {
			return widget;
		}
	}
	return nullptr;
}

void MessageBoxService::setup(QMessageBox &messageBox, QMessageBox::Icon icon, const QString &title, const QString &text)
{
	messageBox.setWindowTitle(title);
	messageBox.setText(text);
	messageBox.setIcon(icon);

	if (PopTheme::isActive()) {
		auto iconPath = icon == QMessageBox::Question ? QLatin1String(":/icons/controls/question.svg") : QLatin1String(":/icons/controls/warning.svg");
		messageBox.setIconPixmap(QIcon(iconPath).pixmap(QSize(48, 48)));
	}
}

void MessageBoxService::setStyleName(QAbstractButton *button, const QString &name)
{
	// The message box already styled the button when it was added
	button->setObjectName(name);
	button->style()->unpolish(button);
	button->style()->polish(button);
}

int MessageBoxService::ask(QMessageBox::Icon icon, const QString &title, const QString &text, QMessageBox::StandardButtons buttons)
{
	QMessageBox messageBox(parentWindow());
	setup(messageBox, icon, title, text);
	messageBox.setStandardButtons(buttons);

	auto acceptButton = messageBox.button(buttons.testFlag(QMessageBox::Yes) ? QMessageBox::Yes : QMessageBox::Ok);
	setStyleName(acceptButton, PopTheme::primaryButtonName());
	return messageBox.exec();
}

MessageBoxResponse MessageBoxService::askToSave(const QString &title, const QString &question, const QString &info, const QString &saveText, const QString &discardText, const QString &discardAllText)
{
	QMessageBox messageBox(parentWindow());
	messageBox.setTextFormat(Qt::PlainText); // The question can contain a filename
	setup(messageBox, QMessageBox::Warning, title, question);
	messageBox.setInformativeText(info);

	auto saveButton = messageBox.addButton(saveText, QMessageBox::AcceptRole);
	auto cancelButton = messageBox.addButton(tr("Cancel"), QMessageBox::RejectRole);
	auto discardButton = messageBox.addButton(discardText, QMessageBox::DestructiveRole);
	auto discardAllButton = discardAllText.isEmpty() ? nullptr : messageBox.addButton(discardAllText, QMessageBox::DestructiveRole);

	setStyleName(saveButton, PopTheme::primaryButtonName());
	setStyleName(discardButton, PopTheme::dangerButtonName());
	if (discardAllButton != nullptr) {
		setStyleName(discardAllButton, PopTheme::dangerButtonName());
	}

	messageBox.setDefaultButton(saveButton);
	messageBox.setEscapeButton(cancelButton);
	messageBox.exec();

	auto clickedButton = messageBox.clickedButton();
	if (clickedButton == saveButton) {
		return MessageBoxResponse::Yes;
	} else if (clickedButton == discardButton) {
		return MessageBoxResponse::No;
	} else if (discardAllButton != nullptr && clickedButton == discardAllButton) {
		return MessageBoxResponse::NoToAll;
	}
	return MessageBoxResponse::Cancel;
}
