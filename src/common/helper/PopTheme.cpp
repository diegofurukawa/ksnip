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

#include "PopTheme.h"

#include <QStyleFactory>

namespace {

struct ThemeColors
{
	QString window;
	QString base;
	QString text;
	QString disabledText;
	QString selection;
	QString accent;
	QString accentHover;
	QString hover;
	QString pressed;
	QString border;
	QString menu;
	QString title;
	QString danger;
	QString iconFolder;
};

ThemeColors colorsFor(bool dark)
{
	ThemeColors colors;
	colors.window = dark ? QLatin1String("#303030") : QLatin1String("#f6f6f6");
	colors.base = dark ? QLatin1String("#272727") : QLatin1String("#ffffff");
	colors.text = dark ? QLatin1String("#cccccc") : QLatin1String("#292929");
	colors.disabledText = dark ? QLatin1String("#919190") : QLatin1String("#929595");
	colors.selection = dark ? QLatin1String("#94ebeb") : QLatin1String("#48b9c7");
	colors.accent = dark ? QLatin1String("#fbb86c") : QLatin1String("#ffad00");
	colors.accentHover = dark ? QLatin1String("#ffc98c") : QLatin1String("#ffbd33");
	colors.hover = dark ? QLatin1String("#414141") : QLatin1String("#e6e6e6");
	colors.pressed = dark ? QLatin1String("#1f1f1f") : QLatin1String("#d2d2d2");
	colors.border = dark ? QLatin1String("#4a4a4a") : QLatin1String("#c8c8c8");
	colors.menu = dark ? QLatin1String("#2f2f2f") : QLatin1String("#ffffff");
	colors.title = dark ? QLatin1String("#6acad8") : QLatin1String("#00496d");
	colors.danger = dark ? QLatin1String("#ff8a80") : QLatin1String("#b3261e");
	colors.iconFolder = dark ? QLatin1String(":/icons/controls/light") : QLatin1String(":/icons/controls/dark");
	return colors;
}

// Rules must always name a specific widget type. A generic QWidget rule would
// also reach the snipping area and the pinned windows.
const char *const StyleSheetTemplate = R"(
QMenuBar { background: @window; border: none; }
QMenuBar::item { background: transparent; padding: 5px 9px; border-bottom: 2px solid transparent; }
QMenuBar::item:selected, QMenuBar::item:pressed { background: @hover; border-bottom: 2px solid @selection; }

QMenu { background: @menu; border: 1px solid @border; padding: 4px 0px; }
QMenu::item { padding: 5px 26px 5px 10px; }
QMenu::item:selected { background: @selection; color: #000000; }
QMenu::item:disabled { background: transparent; color: @disabledText; }
QMenu::separator { height: 1px; background: @border; margin: 4px 0px; }
QMenu::icon { padding-left: 8px; }
QMenu::right-arrow { image: url(@icons/arrowRight.svg); width: 14px; height: 14px; margin-right: 6px; }

QToolTip { background: @base; color: @text; border: 1px solid @border; padding: 4px; }

QPushButton { background: @window; color: @text; border: 1px solid @border; border-radius: 4px; padding: 4px 12px; min-height: 18px; }
QPushButton:hover { background: @hover; }
QPushButton:pressed, QPushButton:checked { background: @pressed; }
QPushButton:focus { border-color: @selection; }
QPushButton:disabled { color: @disabledText; }

QToolButton { background: transparent; color: @text; border: 1px solid transparent; border-radius: 4px; padding: 2px; }
QToolButton:hover { background: @hover; }
QToolButton:pressed, QToolButton:checked { background: @pressed; border-color: @border; }
QToolButton:disabled { color: @disabledText; }
QToolButton[popupMode="1"] { padding-right: 16px; }
QToolButton::menu-button { background: transparent; border: none; width: 14px; }
QToolButton::menu-arrow { image: url(@icons/arrowDown.svg); width: 12px; height: 12px; }

QPushButton#primaryButton, QToolButton#primaryButton { background: @accent; color: #000000; border: 1px solid @accent; }
QPushButton#primaryButton:hover, QToolButton#primaryButton:hover { background: @accentHover; border-color: @accentHover; }
QPushButton#dangerButton { color: @danger; border: 1px solid @danger; }
QPushButton#dangerButton:hover { background: @danger; color: @base; }

QDialogButtonBox { dialogbuttonbox-buttons-have-icons: 0; button-layout: 3; }
QMessageBox QPushButton { padding: 5px 14px; }
QMessageBox QLabel#qt_msgbox_label, QMessageBox QLabel#qt_msgbox_informativelabel { qproperty-indent: 0; qproperty-alignment: AlignLeft; padding-left: 8px; }
QMessageBox QLabel#qt_msgbox_label { font-weight: bold; padding-top: 4px; }

QToolButton#primaryButton { padding: 2px 24px 2px 6px; }
QToolButton#primaryButton::menu-button { width: 18px; }
QToolButton#primaryButton::menu-arrow { image: url(:/icons/controls/dark/arrowDown.svg); }

QToolBar { spacing: 4px; padding: 4px 8px; }
QToolBar::separator { background: @border; width: 1px; margin: 5px 5px; }

QLineEdit, QAbstractSpinBox, QComboBox { background: @base; border: 1px solid @border; border-radius: 4px; padding: 3px 5px; min-height: 18px; selection-background-color: @selection; selection-color: #000000; }
QLineEdit:focus, QAbstractSpinBox:focus, QComboBox:focus { border-color: @accent; }
QLineEdit:disabled, QAbstractSpinBox:disabled, QComboBox:disabled { background: @window; }
QAbstractSpinBox { padding-right: 16px; }
QAbstractSpinBox::up-button, QAbstractSpinBox::down-button { subcontrol-origin: border; background: transparent; border: none; width: 16px; }
QAbstractSpinBox::up-button { subcontrol-position: top right; }
QAbstractSpinBox::down-button { subcontrol-position: bottom right; }
QAbstractSpinBox::up-button:hover, QAbstractSpinBox::down-button:hover { background: @hover; }
QAbstractSpinBox::up-arrow { image: url(@icons/arrowUp.svg); width: 10px; height: 10px; }
QAbstractSpinBox::down-arrow { image: url(@icons/arrowDown.svg); width: 10px; height: 10px; }
QComboBox { padding-right: 20px; }
QComboBox::drop-down { subcontrol-origin: border; subcontrol-position: center right; border: none; width: 20px; }
QComboBox::down-arrow { image: url(@icons/arrowDown.svg); width: 14px; height: 14px; }
QComboBox QAbstractItemView { background: @menu; border: 1px solid @border; }

QCheckBox, QRadioButton { spacing: 7px; }
QCheckBox::indicator, QRadioButton::indicator { background: @base; border: 1px solid @disabledText; width: 14px; height: 14px; }
QCheckBox::indicator { border-radius: 3px; }
QRadioButton::indicator { border-radius: 8px; }
QCheckBox::indicator:hover, QRadioButton::indicator:hover { border-color: @selection; }
QCheckBox::indicator:checked { background: @selection; border-color: @selection; image: url(:/icons/controls/check.svg); }
QRadioButton::indicator:checked { border-color: @selection; background: qradialgradient(cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 @selection, stop:0.55 @selection, stop:0.65 @base, stop:1 @base); }
QCheckBox::indicator:disabled, QRadioButton::indicator:disabled { background: @window; border-color: @border; }
QCheckBox::indicator:checked:disabled { background: @disabledText; }

QGroupBox { border: 1px solid @border; border-radius: 4px; margin-top: 24px; padding: 6px; }
QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; padding: 2px 2px 6px 2px; }

QTabWidget::pane { border: none; border-top: 1px solid @border; }
QTabBar { qproperty-drawBase: 0; }
QTabBar::tab { background: transparent; color: @disabledText; padding: 7px 12px; border: none; border-bottom: 2px solid transparent; }
QTabBar::tab:hover { background: @hover; color: @text; }
QTabBar::tab:selected { color: @text; border-bottom: 2px solid @selection; }
QTabBar::close-button { image: url(@icons/close.svg); border-radius: 3px; }
QTabBar::close-button:hover { background: @border; }

QTreeView, QListView, QTableView { background: @base; border: 1px solid @border; border-radius: 4px; outline: none; }
QTreeView::item { padding: 3px 2px; }
QTreeView::branch:has-children:open { image: url(@icons/arrowDown.svg); }
QTreeView::branch:has-children:closed { image: url(@icons/arrowRight.svg); }
QTreeView::branch:has-children:open:selected { image: url(:/icons/controls/dark/arrowDown.svg); }
QTreeView::branch:has-children:closed:selected { image: url(:/icons/controls/dark/arrowRight.svg); }
QHeaderView::section { background: @window; color: @text; border: none; border-right: 1px solid @border; border-bottom: 1px solid @border; padding: 4px 6px; }

QScrollBar { background: transparent; border: none; }
QScrollBar:vertical { width: 12px; }
QScrollBar:horizontal { height: 12px; }
QScrollBar::handle { background: @disabledText; border-radius: 3px; margin: 3px; }
QScrollBar::handle:hover { background: @text; }
QScrollBar::handle:vertical { min-height: 28px; }
QScrollBar::handle:horizontal { min-width: 28px; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }

SettingsDialog > QGroupBox { border: none; font-weight: normal; padding: 6px 4px; }
SettingsDialog > QGroupBox::title { color: @title; }
SettingsDialog > QTreeView { background: transparent; border: none; }
SettingsDialog > QTreeView::item { padding: 4px 2px; }
SettingsDialog > QTreeView::item:hover:!selected { background: @hover; }
)";

} // namespace

bool PopTheme::mIsActive = false;

void PopTheme::apply(bool dark, QApplication &app)
{
	app.setStyle(QStyleFactory::create(QLatin1String("Fusion")));
	app.setPalette(palette(dark));
	app.setStyleSheet(styleSheet(dark));
	mIsActive = true;
}

bool PopTheme::isActive()
{
	return mIsActive;
}

QPalette PopTheme::palette(bool dark)
{
	const auto colors = colorsFor(dark);
	const QColor window(colors.window);
	const QColor base(colors.base);
	const QColor text(colors.text);
	const QColor disabledText(colors.disabledText);
	const QColor selection(colors.selection);

	QPalette palette(window);
	palette.setColor(QPalette::Window, window);
	palette.setColor(QPalette::WindowText, text);
	palette.setColor(QPalette::Base, base);
	palette.setColor(QPalette::AlternateBase, window);
	palette.setColor(QPalette::ToolTipBase, base);
	palette.setColor(QPalette::ToolTipText, text);
	palette.setColor(QPalette::PlaceholderText, disabledText);
	palette.setColor(QPalette::Text, text);
	palette.setColor(QPalette::Button, window);
	palette.setColor(QPalette::ButtonText, text);
	palette.setColor(QPalette::BrightText, Qt::red);
	palette.setColor(QPalette::Link, QColor(colors.title));
	palette.setColor(QPalette::Highlight, selection);
	palette.setColor(QPalette::HighlightedText, Qt::black);

	palette.setColor(QPalette::Disabled, QPalette::WindowText, disabledText);
	palette.setColor(QPalette::Disabled, QPalette::Text, disabledText);
	palette.setColor(QPalette::Disabled, QPalette::ButtonText, disabledText);
	palette.setColor(QPalette::Disabled, QPalette::Highlight, QColor(colors.border));
	palette.setColor(QPalette::Disabled, QPalette::HighlightedText, disabledText);
	return palette;
}

QString PopTheme::styleSheet(bool dark)
{
	const auto colors = colorsFor(dark);
	auto styleSheet = QString::fromLatin1(StyleSheetTemplate);

	// Longer names first, @accent is also the beginning of @accentHover.
	styleSheet.replace(QLatin1String("@accentHover"), colors.accentHover);
	styleSheet.replace(QLatin1String("@accent"), colors.accent);
	styleSheet.replace(QLatin1String("@window"), colors.window);
	styleSheet.replace(QLatin1String("@base"), colors.base);
	styleSheet.replace(QLatin1String("@text"), colors.text);
	styleSheet.replace(QLatin1String("@disabledText"), colors.disabledText);
	styleSheet.replace(QLatin1String("@selection"), colors.selection);
	styleSheet.replace(QLatin1String("@hover"), colors.hover);
	styleSheet.replace(QLatin1String("@pressed"), colors.pressed);
	styleSheet.replace(QLatin1String("@border"), colors.border);
	styleSheet.replace(QLatin1String("@menu"), colors.menu);
	styleSheet.replace(QLatin1String("@title"), colors.title);
	styleSheet.replace(QLatin1String("@danger"), colors.danger);
	styleSheet.replace(QLatin1String("@icons"), colors.iconFolder);
	return styleSheet;
}

QString PopTheme::primaryButtonName()
{
	return QLatin1String("primaryButton");
}

QString PopTheme::dangerButtonName()
{
	return QLatin1String("dangerButton");
}
