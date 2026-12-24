/*
 * Copyright (C) 2019 Damir Porobic <https://github.com/damirporobic>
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

#include "TranslationLoader.h"

TranslationLoader::TranslationLoader(const QSharedPointer<ILogger> &logger) :
	mLogger(logger)
{

}

void TranslationLoader::load(const QApplication &app)
{
    auto ksnipTranslator = new QTranslator();
    auto kImageAnnotatorTranslator = new QTranslator();

	auto pathToKsnipTranslations = QString(KSNIP_LANG_INSTALL_DIR);
	auto pathToKImageAnnotatorTranslations = QString(KIMAGEANNOTATOR_LANG_INSTALL_DIR);

	loadTranslations(app, ksnipTranslator, pathToKsnipTranslations, QLatin1String("ksnip"));
	loadTranslations(app, kImageAnnotatorTranslator, pathToKImageAnnotatorTranslations, QLatin1String("kImageAnnotator"));
}

void TranslationLoader::loadTranslations(const QApplication &app, QTranslator *translator, QString &path, const QString &applicationName)
{
	for (const auto &searchPath : searchPaths(path, QCoreApplication::applicationDirPath())) {
		if (loadTranslation(translator, searchPath, applicationName)) {
			app.installTranslator(translator);
			return;
		}
	}

	qWarning("Unable to find any translation files for %s.", qPrintable(applicationName));
}

/*
 * The AppImage path has to be first, otherwise an AppImage would load the
 * translations of another ksnip version installed on the system. It is the same
 * as the absolute path when ksnip itself is installed under /usr.
 */
QStringList TranslationLoader::searchPaths(const QString &path, const QString &applicationDirPath)
{
	return {
		applicationDirPath + QLatin1String("/../..") + path,
		path,
		applicationDirPath + QLatin1String("/") + path,
		applicationDirPath + QLatin1String("/..") + path	// Snap
	};
}

bool TranslationLoader::loadTranslation(QTranslator *translator, const QString &path, const QString &applicationName)
{
	auto separator = QLatin1String("_");
	bool isSuccessful = translator->load(QLocale(), applicationName, separator, path);
	mLogger->log(QString("Loading translation for %1 from %2").arg(applicationName, path), isSuccessful);
	return isSuccessful;
}
