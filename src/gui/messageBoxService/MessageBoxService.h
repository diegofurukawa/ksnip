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

#ifndef KSNIP_MESSAGEBOXSERVICE_H
#define KSNIP_MESSAGEBOXSERVICE_H

#include <QCoreApplication>
#include <QMessageBox>

#include "IMessageBoxService.h"
#include "src/common/enum/MessageBoxResponse.h"

class MessageBoxService : public IMessageBoxService
{
	Q_DECLARE_TR_FUNCTIONS(MessageBoxService)
public:
	explicit MessageBoxService() = default;
	~MessageBoxService() override = default;
	bool yesNo(const QString &title, const QString &question) override;
	MessageBoxResponse saveDiscardCancel(const QString &title, const QString &question, const QString &info, int unsavedCount) override;
	MessageBoxResponse saveAllDiscardAllCancel(const QString &title, const QString &question, const QString &info, int unsavedCount) override;
	void ok(const QString &title, const QString &info) override;
	bool okCancel(const QString &title, const QString &info) override;

private:
	static QWidget *parentWindow();
	static void setup(QMessageBox &messageBox, QMessageBox::Icon icon, const QString &title, const QString &text);
	static void setStyleName(QAbstractButton *button, const QString &name);
	static int ask(QMessageBox::Icon icon, const QString &title, const QString &text, QMessageBox::StandardButtons buttons);
	static MessageBoxResponse askToSave(const QString &title, const QString &question, const QString &info, const QString &saveText, const QString &discardText, const QString &discardAllText);
};

#endif //KSNIP_MESSAGEBOXSERVICE_H
