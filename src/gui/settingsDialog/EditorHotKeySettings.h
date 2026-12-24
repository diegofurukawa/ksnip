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

#ifndef KSNIP_EDITORHOTKEYSETTINGS_H
#define KSNIP_EDITORHOTKEYSETTINGS_H

#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>

#include "src/backend/config/IConfig.h"
#include "src/common/helper/HotKeyProfiles.h"
#include "src/widgets/KeySequenceLineEdit.h"

class EditorHotKeySettings : public QGroupBox
{
	Q_OBJECT
public:
	explicit EditorHotKeySettings(const QList<QKeySequence> &reservedShortcuts, const QSharedPointer<IPlatformChecker> &platformChecker, const QSharedPointer<IConfig> &config);
	~EditorHotKeySettings() override = default;
	void saveSettings();

private:
	QSharedPointer<IConfig> mConfig;
	QSharedPointer<IPlatformChecker> mPlatformChecker;
	QList<QKeySequence> mReservedShortcuts;
	QGridLayout *mLayout;
	KeySequenceLineEdit *mSelectAllLineEdit;
	KeySequenceLineEdit *mSelectAreaLineEdit;
	KeySequenceLineEdit *mCutLineEdit;
	KeySequenceLineEdit *mCopyLineEdit;
	KeySequenceLineEdit *mPasteLineEdit;
	KeySequenceLineEdit *mPasteEmbeddedLineEdit;
	QPushButton *mDefaultsPushButton;
	QLabel *mDuplicatesLabel;

	KeySequenceLineEdit *addHotKey(const QString &name, const QString &toolTip);
	void setHotKeys(const EditorHotKeys &hotKeys);

private slots:
	void updateDuplicatesWarning();
};

#endif //KSNIP_EDITORHOTKEYSETTINGS_H
