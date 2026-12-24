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

#include "EditorHotKeySettings.h"

#include "src/gui/globalHotKeys/HotKeyMap.h"

EditorHotKeySettings::EditorHotKeySettings(const QList<QKeySequence> &reservedShortcuts, const QSharedPointer<IPlatformChecker> &platformChecker, const QSharedPointer<IConfig> &config) :
	mConfig(config),
	mPlatformChecker(platformChecker),
	mReservedShortcuts(reservedShortcuts),
	mLayout(new QGridLayout(this)),
	mDefaultsPushButton(new QPushButton(this)),
	mDuplicatesLabel(new QLabel(this))
{
	Q_ASSERT(mConfig != nullptr);

	mLayout->setAlignment(Qt::AlignTop);
	mLayout->setColumnStretch(1, 1);

	mSelectAllLineEdit = addHotKey(tr("Select All"), tr("Select the whole image."));
	mSelectAreaLineEdit = addHotKey(tr("Select Area"), tr("Select an area of the image with the mouse."));
	mCutLineEdit = addHotKey(tr("Cut"), tr("Copy the selection to the clipboard and erase it from the image."));
	mCopyLineEdit = addHotKey(tr("Copy"), tr("Copy the selection to the clipboard, or the whole image when nothing is selected."));
	mPasteLineEdit = addHotKey(tr("Paste"), tr("Open the image of the clipboard as new capture."));
	mPasteEmbeddedLineEdit = addHotKey(tr("Paste Embedded"), tr("Insert the image of the clipboard into the current image."));

	mDefaultsPushButton->setText(tr("ksnip Defaults"));
	connect(mDefaultsPushButton, &QPushButton::clicked, [this]() { setHotKeys(HotKeyProfiles::editorDefaults()); });
	mLayout->addWidget(mDefaultsPushButton, mLayout->rowCount(), 0, 1, 3, Qt::AlignLeft);

	auto scopeLabel = new QLabel(tr("These HotKeys work only inside the ksnip window."), this);
	scopeLabel->setWordWrap(true);
	mLayout->addWidget(scopeLabel, mLayout->rowCount(), 0, 1, 3);

	mDuplicatesLabel->setWordWrap(true);
	mLayout->addWidget(mDuplicatesLabel, mLayout->rowCount(), 0, 1, 3);

	setTitle(tr("Editor HotKeys"));

	EditorHotKeys hotKeys;
	hotKeys.selectAll = mConfig->selectAllHotKey();
	hotKeys.selectArea = mConfig->selectAreaHotKey();
	hotKeys.cut = mConfig->cutHotKey();
	hotKeys.copy = mConfig->copyHotKey();
	hotKeys.paste = mConfig->pasteHotKey();
	hotKeys.pasteEmbedded = mConfig->pasteEmbeddedHotKey();
	setHotKeys(hotKeys);
}

void EditorHotKeySettings::saveSettings()
{
	mConfig->setSelectAllHotKey(mSelectAllLineEdit->value());
	mConfig->setSelectAreaHotKey(mSelectAreaLineEdit->value());
	mConfig->setCutHotKey(mCutLineEdit->value());
	mConfig->setCopyHotKey(mCopyLineEdit->value());
	mConfig->setPasteHotKey(mPasteLineEdit->value());
	mConfig->setPasteEmbeddedHotKey(mPasteEmbeddedLineEdit->value());
}

KeySequenceLineEdit *EditorHotKeySettings::addHotKey(const QString &name, const QString &toolTip)
{
	auto label = new QLabel(name + QLatin1String(":"), this);
	auto lineEdit = new KeySequenceLineEdit(this, HotKeyMap::instance()->getAllKeys(), mPlatformChecker);
	auto clearPushButton = new QPushButton(tr("Clear"), this);
	label->setToolTip(toolTip);
	lineEdit->setToolTip(toolTip);
	connect(clearPushButton, &QPushButton::clicked, lineEdit, &KeySequenceLineEdit::clear);
	connect(lineEdit, &KeySequenceLineEdit::textChanged, this, &EditorHotKeySettings::updateDuplicatesWarning);

	auto row = mLayout->rowCount();
	mLayout->addWidget(label, row, 0);
	mLayout->addWidget(lineEdit, row, 1);
	mLayout->addWidget(clearPushButton, row, 2);
	return lineEdit;
}

void EditorHotKeySettings::setHotKeys(const EditorHotKeys &hotKeys)
{
	mSelectAllLineEdit->setValue(hotKeys.selectAll);
	mSelectAreaLineEdit->setValue(hotKeys.selectArea);
	mCutLineEdit->setValue(hotKeys.cut);
	mCopyLineEdit->setValue(hotKeys.copy);
	mPasteLineEdit->setValue(hotKeys.paste);
	mPasteEmbeddedLineEdit->setValue(hotKeys.pasteEmbedded);
}

void EditorHotKeySettings::updateDuplicatesWarning()
{
	auto keySequences = mReservedShortcuts;
	for (auto lineEdit : findChildren<KeySequenceLineEdit *>()) {
		keySequences.append(lineEdit->value());
	}

	QStringList names;
	for (const auto &keySequence : HotKeyProfiles::findDuplicates(keySequences)) {
		names.append(keySequence.toString(QKeySequence::NativeText));
	}

	mDuplicatesLabel->setText(names.isEmpty() ? QString() : tr("HotKeys assigned more than once: %1").arg(names.join(QLatin1String(", "))));
}
