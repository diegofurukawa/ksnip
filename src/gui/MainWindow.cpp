/*
 *  Copyright (C) 2016 Damir Porobic <damir.porobic@gmx.com>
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
 *
 */

#include "MainWindow.h"

#if defined(UNIX_X11)
#include "src/backend/imageGrabber/X11Wrapper.h"
#endif

MainWindow::MainWindow(DependencyInjector *dependencyInjector) :
	QMainWindow(),
	mDependencyInjector(dependencyInjector),
	mConfig(mDependencyInjector->get<IConfig>()),
	mImageGrabber(mDependencyInjector->get<IImageGrabber>()),
	mPluginManager(mDependencyInjector->get<IPluginManager>()),
	mTrayIcon(new TrayIcon(mConfig, mDependencyInjector->get<IIconLoader>(), this)),
	mNotificationService(NotificationServiceFactory::create(mTrayIcon, mDependencyInjector->get<IPlatformChecker>(), mConfig)),
	mToolBar(nullptr),
	mImageAnnotator(new KImageAnnotatorAdapter),
	mSaveAsAction(new QAction(this)),
	mSaveAllAction(new QAction(this)),
	mUploadAction(new QAction(this)),
	mCopyAsDataUriAction(new QAction(this)),
	mPrintAction(new QAction(this)),
	mPrintPreviewAction(new QAction(this)),
	mQuitAction(new QAction(this)),
	mCopyPathAction(new QAction(this)),
	mRenameAction(new QAction(this)),
	mOpenDirectoryAction(new QAction(this)),
	mToggleDocksAction(new QAction(this)),
	mSettingsAction(new QAction(this)),
	mAboutAction(new QAction(this)),
	mOpenImageAction(new QAction(this)),
	mScaleAction(new QAction(this)),
	mRotateAction(new QAction(this)),
	mAddWatermarkAction(new QAction(this)),
	mPasteAction(new QAction(this)),
	mPasteEmbeddedAction(new QAction(this)),
	mPinAction(new QAction(this)),
	mRemoveImageAction(new QAction(this)),
	mModifyCanvasAction(new QAction(this)),
	mCloseWindowAction(new QAction(this)),
	mOcrAction(new QAction(this)),
	mRemoveStripAction(new QAction(this)),
	mCutSelectionAction(new QAction(this)),
	mSelectAllAction(new QAction(this)),
	mSelectAreaAction(new QAction(this)),
	mRepeatLastCaptureAction(new QAction(this)),
	mDuplicateTabAction(new QAction(this)),
	mCloseSavedTabsAction(new QAction(this)),
	mCloseAllTabsAction(new QAction(this)),
	mMainLayout(layout()),
	mActionsMenu(new ActionsMenu(mConfig)),
	mRecentImagesMenu(new RecentImagesMenu(mDependencyInjector->get<IRecentImageService>(), this)),
	mClipboard(mDependencyInjector->get<IClipboard>()),
	mCapturePrinter(new CapturePrinter(this)),
	mGlobalHotKeyHandler(new GlobalHotKeyHandler(mImageGrabber->supportedCaptureModes(), mDependencyInjector->get<IPlatformChecker>(), mConfig)),
	mDragAndDropProcessor(new DragAndDropProcessor(this, mDependencyInjector->get<ITempFileProvider>())),
	mUploadHandler(mDependencyInjector->get<IUploadHandler>()),
	mSessionManagerRequestedQuit(false),
	mResizeOnNormalize(false),
	mCaptureHandler(CaptureHandlerFactory::create(mImageAnnotator, mNotificationService, mDependencyInjector, this)),
	mPinWindowHandler(mDependencyInjector->get<IPinWindowHandler>()),
	mVisibilityHandler(WidgetVisibilityHandlerFactory::create(this, mDependencyInjector->get<IPlatformChecker>())),
	mFileDialogService(mDependencyInjector->get<IFileDialogService>()),
	mWindowResizer(new WindowResizer(this, mConfig, this)),
	mActionProcessor(new ActionProcessor),
	mSavePathProvider(mDependencyInjector->get<ISavePathProvider>()),
	mOcrWindowHandler(mDependencyInjector->get<IOcrWindowHandler>()),
	mDelayHandler(mDependencyInjector->get<IDelayHandler>()),
	mLastCapture(mConfig->captureMode(), mConfig->captureCursor(), mConfig->captureDelay())
{
	initGui();

	setPosition();

	auto coreApplication = dynamic_cast<QApplication *>(QCoreApplication::instance());
	connect(coreApplication, &QGuiApplication::commitDataRequest, this, &MainWindow::sessionFinished);

	setAcceptDrops(true);
	coreApplication->installEventFilter(mDragAndDropProcessor);
	connect(mDragAndDropProcessor, &DragAndDropProcessor::fileDropped, this, &MainWindow::loadImageFromFile);
	connect(mDragAndDropProcessor, &DragAndDropProcessor::imageDropped, this, &MainWindow::loadImageFromPixmap);

	connect(mConfig.data(), &IConfig::annotatorConfigChanged, this, &MainWindow::setupImageAnnotator);
	connect(mConfig.data(), &IConfig::editorHotKeysChanged, this, &MainWindow::setupEditorHotKeys);

	connect(mImageGrabber.data(), &IImageGrabber::finished, this, &MainWindow::processCapture);
	connect(mImageGrabber.data(), &IImageGrabber::canceled, this, &MainWindow::captureCanceled);
	connect(mImageGrabber.data(), &IImageGrabber::canceled, mActionProcessor, &ActionProcessor::captureCanceled);

	connect(mGlobalHotKeyHandler, &GlobalHotKeyHandler::captureTriggered, this, &MainWindow::triggerCapture);
	connect(mGlobalHotKeyHandler, &GlobalHotKeyHandler::actionTriggered, this, &MainWindow::actionTriggered);
	connect(mGlobalHotKeyHandler, &GlobalHotKeyHandler::repeatLastCaptureTriggered, this, &MainWindow::repeatLastCapture);
	connect(mGlobalHotKeyHandler, &GlobalHotKeyHandler::registrationFailed, this, &MainWindow::hotKeyRegistrationFailed);

	connect(mUploadHandler.data(), &IUploadHandler::finished, this, &MainWindow::uploadFinished);

	connect(mRecentImagesMenu, &RecentImagesMenu::openRecentSelected, this, &MainWindow::loadImageFromFile);

	connect(this, &MainWindow::imageLoaded, mActionProcessor, &ActionProcessor::captureFinished);
	connect(mActionProcessor, &ActionProcessor::triggerCapture, this, &MainWindow::capture);
	connect(mActionProcessor, &ActionProcessor::triggerPinImage, mPinAction, &QAction::trigger);
	connect(mActionProcessor, &ActionProcessor::triggerUpload, mUploadAction, &QAction::trigger);
	connect(mActionProcessor, &ActionProcessor::triggerOpenDirectory, mCaptureHandler, &ICaptureHandler::openDirectory);
	connect(mActionProcessor, &ActionProcessor::triggerCopyToClipboard, mToolBar->copyToClipboardAction(), &QAction::trigger);
	connect(mActionProcessor, &ActionProcessor::triggerSave, mToolBar->saveAction(), &QAction::trigger);
	connect(mActionProcessor, &ActionProcessor::triggerShow, this, &MainWindow::showAfterAction);

	mCaptureHandler->addListener(this);

	handleGuiStartup();
	setupImageAnnotator();
	setupEditorHotKeys();
	resize(minimumSize());
	loadSettings();
}

MainWindow::~MainWindow()
{
	delete mImageAnnotator;
	delete mCapturePrinter;
	delete mDragAndDropProcessor;
	delete mCaptureHandler;
	delete mVisibilityHandler;
	delete mWindowResizer;
	delete mActionProcessor;
	delete mActionsMenu;
}

void MainWindow::handleGuiStartup()
{
	if (mConfig->captureOnStartup()) {
		triggerCapture(mConfig->captureMode());
	} else if (mTrayIcon->isVisible() && mConfig->startMinimizedToTray()) {
		showHidden();
	} else {
		showEmpty();
	}
}

void MainWindow::setPosition()
{
	auto position = mConfig->windowPosition();
	auto desktopGeometry = QApplication::primaryScreen()->geometry();

	if(!desktopGeometry.contains(position)) {
		auto screenCenter = desktopGeometry.center();
		auto mainWindowSize = size();
		position = QPoint(screenCenter.x() - mainWindowSize.width() / 2, screenCenter.y() - mainWindowSize.height() / 2);
	}
	move(position);
}

void MainWindow::captureScreenshot(CaptureModes captureMode, bool captureCursor, int delay)
{
	mImageGrabber->grabImage(captureMode, captureCursor, delay);
}

void MainWindow::requestCapture(CaptureModes captureMode, bool captureCursor, int delay)
{
	if(!mCaptureHandler->canTakeNew()){
		return;
	}

	mLastCapture.requested(captureMode, captureCursor, delay);
	captureScreenshot(captureMode, captureCursor, delay);
}

void MainWindow::quit()
{
	if(!mCaptureHandler->canClose()){
		return;
	}

	mTrayIcon->hide();
	QCoreApplication::exit(0);
}

void MainWindow::processCapture(const CaptureDto &capture)
{
	if (!capture.isValid()) {
		auto title = tr("Unable to show image");
		auto message = tr("No image provided but one was expected.");
		NotifyOperation operation(title, message, NotificationTypes::Critical, mNotificationService, mConfig);
		operation.execute();
		showEmpty();
		return;
	}

	mLastCapture.finished();
	processImage(capture);
	capturePostProcessing();
}

void MainWindow::processImage(const CaptureDto &capture)
{
	mCaptureHandler->load(capture);
	if (!mActionProcessor->isActionInProgress()) { 	// The action processor handles the showing of the main window
		showDefault();
	}
	captureChanged();
	setEnablements(true);
	emit imageLoaded();
}

DragContent MainWindow::dragContent() const
{
	return DragContent(mCaptureHandler->image(), mCaptureHandler->path(), mCaptureHandler->isSaved());
}

void MainWindow::resizeToContent()
{
	if(!mToolBar->isCollapsed() || mImageAnnotator->isVisible()) {
		mMainLayout->setSizeConstraint(QLayout::SetFixedSize); // Workaround that allows us to return to toolbar only size
		QMainWindow::adjustSize();
	} else {
		setFixedSize(menuBar()->sizeHint());
	}
	mMainLayout->setSizeConstraint(QLayout::SetMinAndMaxSize);
	mMainLayout->activate(); // Otherwise the size is still fixed here
	setMinimumSize(minimumSizeHint()); // Workaround for issue #588

	// Small captures don't need more space but the tabs and settings do
	const auto preferredWidth = 1000;
	if (mImageAnnotator->isVisible() && width() < preferredWidth) {
		resize(qMin(preferredWidth, screen()->availableGeometry().width()), height());
	}
}

void MainWindow::rememberTiledSize()
{
	// Hiding the window for a capture makes the window manager forget that it is tiled, but it is shown
	// again with the same size. The size tells later that the window must not be resized to its content.
#if defined(UNIX_X11)
	if (QGuiApplication::platformName() == QLatin1String("xcb") && X11Wrapper::isWindowTiled(winId())) {
		mTiledSize = size();
	}
#endif
}

bool MainWindow::isWindowMaximized()
{
	rememberTiledSize();
	return mVisibilityHandler->isMaximized() || size() == mTiledSize;
}

void MainWindow::capturePostProcessing()
{
	if (mConfig->autoCopyToClipboardNewCaptures()) {
		copyCaptureToClipboard();
	}

	if (mConfig->autoSaveNewCaptures()) {
		mCaptureHandler->save();
	}
}

void MainWindow::showEmpty()
{
	mVisibilityHandler->show();
	captureChanged();
	setEnablements(false);
}

void MainWindow::showHidden()
{
	captureChanged();
	setEnablements(false);
	mVisibilityHandler->hide();
}

void MainWindow::showDefault()
{
	auto enforceVisible = mConfig->showMainWindowAfterTakingScreenshotEnabled();
	enforceVisible ? mVisibilityHandler->enforceVisible() : mVisibilityHandler->restoreState();

	mWindowResizer->resize();
}

QMenu* MainWindow::createPopupMenu()
{
	// Filtering out the option to hide main toolbar which should no be allowed.
	auto filteredMenu = QMainWindow::createPopupMenu();
	filteredMenu->removeAction(mToolBar->toggleViewAction());
	return filteredMenu;
}

QSize MainWindow::sizeHint() const
{
	auto minHeight = mToolBar->sizeHint().height();
	auto minWidth = mToolBar->sizeHint().width();
	auto annotatorSize = mImageAnnotator->sizeHint();
	auto height = minHeight + annotatorSize.height();
	auto width = minWidth > annotatorSize.width() ? minWidth : annotatorSize.width();
	return { width, height };
}

void MainWindow::moveEvent(QMoveEvent* event)
{
	mConfig->setWindowPosition(pos());
	QWidget::moveEvent(event);
}

void MainWindow::closeEvent(QCloseEvent* event)
{
	if (!mSessionManagerRequestedQuit) {
		event->ignore();
	}

	if (mTrayIcon->isVisible() && mConfig->closeToTray()) {
		rememberTiledSize();
		mVisibilityHandler->hide();
	} else {
		quit();
	}
}

void MainWindow::changeEvent(QEvent *event)
{
	if (event->type() == QEvent::WindowStateChange) {
		if(mResizeOnNormalize && !isMaximized()) {
			mResizeOnNormalize = false;
			resizeToContent();
		} else if(isMinimized() && mTrayIcon->isVisible() && mConfig->minimizeToTray() && !mVisibilityHandler->isRestoring()) {
			event->ignore();
			rememberTiledSize();
			mVisibilityHandler->hide();
		}
		mVisibilityHandler->updateState();
	}
	QWidget::changeEvent(event);
}

void MainWindow::captureChanged()
{
	mToolBar->setSaveActionEnabled(!mCaptureHandler->isSaved());
	mCopyPathAction->setEnabled(mCaptureHandler->isPathValid());
	mRenameAction->setEnabled(mCaptureHandler->isPathValid());
	mOpenDirectoryAction->setEnabled(mCaptureHandler->isPathValid());
	mRemoveImageAction->setEnabled(mCaptureHandler->isPathValid());
	updateApplicationTitle();
}

void MainWindow::updateApplicationTitle()
{
	auto path = mCaptureHandler->path();
	auto isUnsaved = !mCaptureHandler->isSaved();
	auto applicationTitle = ApplicationTitleProvider::getApplicationTitle(QApplication::applicationName(), path, tr("Unsaved"), isUnsaved);
	setWindowTitle(applicationTitle);
}

void MainWindow::setEnablements(bool enabled)
{
	mPrintAction->setEnabled(enabled);
	mPrintPreviewAction->setEnabled(enabled);
	mUploadAction->setEnabled(enabled);
	mCopyAsDataUriAction->setEnabled(enabled);
	mScaleAction->setEnabled(enabled);
	mRotateAction->setEnabled(enabled);
	mAddWatermarkAction->setEnabled(enabled);
	mToolBar->setCopyActionEnabled(enabled);
	mToolBar->setCropEnabled(enabled);
	mSaveAsAction->setEnabled(enabled);
	mSaveAllAction->setEnabled(enabled);
	mPinAction->setEnabled(enabled);
	mPasteEmbeddedAction->setEnabled(mClipboard->isPixmap() && mImageAnnotator->isVisible());
	mRenameAction->setEnabled(enabled);
	mModifyCanvasAction->setEnabled(enabled);
	mRemoveStripAction->setEnabled(enabled);
	mCutSelectionAction->setEnabled(enabled && mImageAnnotator->hasSelection());
	mSelectAllAction->setEnabled(enabled);
	mSelectAreaAction->setEnabled(enabled);
	mDuplicateTabAction->setEnabled(enabled && mCaptureHandler->supportsTabs());
	mCloseSavedTabsAction->setEnabled(enabled && mCaptureHandler->supportsTabs());
	mCloseAllTabsAction->setEnabled(enabled && mCaptureHandler->supportsTabs());
	mActionProcessor->setPostProcessingEnabled(enabled);
	mOcrAction->setEnabled(mPluginManager->isAvailable(PluginType::Ocr) && enabled);
}

void MainWindow::loadSettings()
{
	mToolBar->selectCaptureMode(mConfig->captureMode());
	mToolBar->setCaptureDelay(mConfig->captureDelay() / 1000);

	if(mConfig->autoHideDocks()) {
		toggleDocks();
	}
}

void MainWindow::triggerCapture(CaptureModes captureMode)
{
	if(!mCaptureHandler->canTakeNew()){
		return;
	}

	mConfig->setCaptureMode(captureMode);

	capture(captureMode, mConfig->captureCursor(), mConfig->captureDelay());
}

void MainWindow::capture(CaptureModes captureMode, bool captureCursor, int delay)
{
	mLastCapture.requested(captureMode, captureCursor, delay);

	auto isMainWindowVisible = !isMinimized();
	auto adjustedDelay = mDelayHandler->getDelay(delay, isMainWindowVisible);

	hideMainWindowIfRequired();

	captureScreenshot(captureMode, captureCursor, adjustedDelay);
}

void MainWindow::hideMainWindowIfRequired()
{
	if (mConfig->hideMainWindowDuringScreenshot()) {
		rememberTiledSize();
		mVisibilityHandler->makeInvisible();
	}
}

void MainWindow::toggleDocks()
{
	auto newIsCollapsedState = !mToolBar->isCollapsed();

	mToolBar->setCollapsed(newIsCollapsedState);
	mImageAnnotator->setSettingsCollapsed(newIsCollapsedState);

	auto collapsedToggleText = newIsCollapsedState ? tr("Show Docks") : tr("Hide Docks");
	mToggleDocksAction->setText(collapsedToggleText);

	mWindowResizer->resize();
}

void MainWindow::initGui()
{
	auto iconLoader = mDependencyInjector->get<IIconLoader>();

	setWindowIcon(iconLoader->load(QLatin1String("ksnip")));

	mToolBar = new MainToolBar(
			mImageGrabber->supportedCaptureModes(),
			mImageAnnotator->undoAction(),
			mImageAnnotator->redoAction(),
			iconLoader,
			mDependencyInjector->get<IScaledSizeProvider>());

	connect(mToolBar, &MainToolBar::captureModeSelected, this, &MainWindow::triggerCapture);
	connect(mToolBar, &MainToolBar::saveActionTriggered, this, &MainWindow::saveClicked);
	connect(mToolBar, &MainToolBar::copyActionTriggered, this, &MainWindow::copyClicked);
	connect(mToolBar, &MainToolBar::captureDelayChanged, this, &MainWindow::captureDelayChanged);
	connect(mToolBar, &MainToolBar::cropActionTriggered, mImageAnnotator, &IImageAnnotator::showCropper);

	mSaveAsAction->setText(tr("Save As..."));
	mSaveAsAction->setShortcut(Qt::ALT | Qt::Key_S);
	mSaveAsAction->setIcon(iconLoader->loadForTheme(QLatin1String("saveAs")));
	connect(mSaveAsAction, &QAction::triggered, this, &MainWindow::saveAsClicked);

	mSaveAllAction->setText(tr("Save All"));
	mSaveAllAction->setShortcut(Qt::CTRL | Qt::SHIFT | Qt::Key_S);
	mSaveAllAction->setIcon(iconLoader->loadForTheme(QLatin1String("save")));
	connect(mSaveAllAction, &QAction::triggered, this, &MainWindow::saveAllClicked);

	mUploadAction->setText(tr("Upload"));
	mUploadAction->setToolTip(tr("Upload triggerCapture to external source"));
	mUploadAction->setShortcut(Qt::SHIFT | Qt::Key_U);
	connect(mUploadAction, &QAction::triggered, this, &MainWindow::upload);

	mCopyAsDataUriAction->setText(tr("Copy as data URI"));
	mCopyAsDataUriAction->setToolTip(tr("Copy triggerCapture to system clipboard"));
	connect(mCopyAsDataUriAction, &QAction::triggered, this, &MainWindow::copyAsDataUri);

	mPrintAction->setText(tr("Print"));
	mPrintAction->setToolTip(tr("Opens printer dialog and provide option to print image"));
	mPrintAction->setShortcut(Qt::CTRL | Qt::Key_P);
	mPrintAction->setIcon(QIcon::fromTheme(QLatin1String("document-print")));
	connect(mPrintAction, &QAction::triggered, this, &MainWindow::printClicked);

	mPrintPreviewAction->setText(tr("Print Preview"));
	mPrintPreviewAction->setToolTip(tr("Opens Print Preview dialog where the image "
									   "orientation can be changed"));
	mPrintPreviewAction->setIcon(QIcon::fromTheme(QLatin1String("document-print-preview")));
	connect(mPrintPreviewAction, &QAction::triggered, this, &MainWindow::printPreviewClicked);

	mScaleAction->setText(tr("Scale"));
	mScaleAction->setToolTip(tr("Scale Image"));
	mScaleAction->setShortcut(Qt::SHIFT | Qt::Key_S);
	connect(mScaleAction, &QAction::triggered, this, &MainWindow::showScaleDialog);

	mRotateAction->setText(tr("Rotate"));
	mRotateAction->setToolTip(tr("Rotate Image"));
	mRotateAction->setShortcut(Qt::SHIFT | Qt::Key_O);
	connect(mRotateAction, &QAction::triggered, this, &MainWindow::showRotateDialog);

	mAddWatermarkAction->setText(tr("Add Watermark"));
	mAddWatermarkAction->setToolTip(tr("Add Watermark to captured image. Multiple watermarks can be added."));
	mAddWatermarkAction->setShortcut(Qt::SHIFT | Qt::Key_W);
	connect(mAddWatermarkAction, &QAction::triggered, this, &MainWindow::addWatermark);

	mQuitAction->setText(tr("Quit"));
	mQuitAction->setShortcut(Qt::CTRL | Qt::Key_Q);
	mQuitAction->setIcon(QIcon::fromTheme(QLatin1String("application-exit")));
	connect(mQuitAction, &QAction::triggered, this, &MainWindow::quit);

	mCloseWindowAction->setText(tr("Close Window"));
	mCloseWindowAction->setShortcut(Qt::SHIFT | Qt::Key_Escape);
	mCloseWindowAction->setIcon(QIcon::fromTheme(QLatin1String("window-close")));
	connect(mCloseWindowAction, &QAction::triggered, this, &MainWindow::close);

	mCopyPathAction->setText(tr("Copy Path"));
	connect(mCopyPathAction, &QAction::triggered, mCaptureHandler, &ICaptureHandler::copyPath);

	mRenameAction->setText(tr("Rename"));
	mRenameAction->setShortcut(Qt::Key_F2);
	connect(mRenameAction, &QAction::triggered, mCaptureHandler, &ICaptureHandler::rename);

	mOpenDirectoryAction->setText(tr("Open Directory"));
	mOpenDirectoryAction->setShortcut(Qt::CTRL | Qt::SHIFT | Qt::Key_O);
	connect(mOpenDirectoryAction, &QAction::triggered, mCaptureHandler, &ICaptureHandler::openDirectory);

	mToggleDocksAction->setText(tr("Hide Docks"));
	mToggleDocksAction->setShortcut(Qt::Key_Tab);
	connect(mToggleDocksAction, &QAction::triggered, this, &MainWindow::toggleDocks);

	mSettingsAction->setText(tr("Settings"));
	mSettingsAction->setIcon(QIcon::fromTheme(QLatin1String("emblem-system")));
	mSettingsAction->setShortcut(Qt::ALT | Qt::Key_F7);
	connect(mSettingsAction, &QAction::triggered, this, &MainWindow::showSettingsDialog);

	mAboutAction->setText(tr("&About"));
	mAboutAction->setIcon(iconLoader->load(QLatin1String("ksnip")));
	connect(mAboutAction, &QAction::triggered, this, &MainWindow::showAboutDialog);

	mOpenImageAction->setText(tr("Open"));
	mOpenImageAction->setIcon(QIcon::fromTheme(QLatin1String("document-open")));
	mOpenImageAction->setShortcut(Qt::CTRL | Qt::Key_O);
	connect(mOpenImageAction, &QAction::triggered, this, &MainWindow::showOpenImageDialog);

	mRecentImagesMenu->setTitle(tr("Open &Recent"));
	mRecentImagesMenu->setIcon(QIcon::fromTheme(QLatin1String("document-open")));

	mPasteAction->setText(tr("Paste"));
	mPasteAction->setIcon(iconLoader->loadForTheme(QLatin1String("paste")));
	mPasteAction->setEnabled(mClipboard->isPixmap());
	connect(mPasteAction, &QAction::triggered, this, &MainWindow::pasteFromClipboard);
	connect(mClipboard.data(), &IClipboard::changed, mPasteAction, &QAction::setEnabled);

	mPasteEmbeddedAction->setText(tr("Paste Embedded"));
	mPasteEmbeddedAction->setIcon(iconLoader->loadForTheme(QLatin1String("pasteEmbedded")));
	mPasteEmbeddedAction->setEnabled(mClipboard->isPixmap() && mImageAnnotator->isVisible());
	connect(mPasteEmbeddedAction, &QAction::triggered, this, &MainWindow::pasteEmbeddedFromClipboard);
	connect(mClipboard.data(), &IClipboard::changed, [this] (bool isPixmap){ mPasteEmbeddedAction->setEnabled(isPixmap && mImageAnnotator->isVisible()); });

	mPinAction->setText(tr("Pin"));
	mPinAction->setToolTip(tr("Pin screenshot to foreground in frameless window"));
	mPinAction->setShortcut(Qt::SHIFT | Qt::Key_P);
	mPinAction->setIcon(iconLoader->loadForTheme(QLatin1String("pin")));
	connect(mPinAction, &QAction::triggered, this, &MainWindow::showPinWindow);

	mRemoveImageAction->setText(tr("Delete"));
	mRemoveImageAction->setShortcut(Qt::CTRL | Qt::Key_Delete);
	mRemoveImageAction->setIcon(iconLoader->loadForTheme(QLatin1String("delete")));
	connect(mRemoveImageAction, &QAction::triggered, mCaptureHandler, &ICaptureHandler::removeImage);

	mModifyCanvasAction->setText(tr("Modify Canvas"));
	connect(mModifyCanvasAction, &QAction::triggered, mImageAnnotator, &IImageAnnotator::showCanvasModifier);

	mRemoveStripAction->setText(tr("Remove Strip"));
	mRemoveStripAction->setShortcut(Qt::SHIFT | Qt::Key_T);
	connect(mRemoveStripAction, &QAction::triggered, mImageAnnotator, &IImageAnnotator::showCutter);

	mCutSelectionAction->setText(tr("Cut"));
	connect(mCutSelectionAction, &QAction::triggered, this, &MainWindow::cutSelection);
	connect(mImageAnnotator, &IImageAnnotator::selectionChanged, mCutSelectionAction, &QAction::setEnabled);

	mSelectAllAction->setText(tr("Select All"));
	connect(mSelectAllAction, &QAction::triggered, mImageAnnotator, &IImageAnnotator::selectAll);

	mSelectAreaAction->setText(tr("Select Area"));
	connect(mSelectAreaAction, &QAction::triggered, mImageAnnotator, &IImageAnnotator::startAreaSelection);

	mRepeatLastCaptureAction->setText(tr("Repeat last Capture"));
	connect(mRepeatLastCaptureAction, &QAction::triggered, this, &MainWindow::repeatLastCapture);

	mDuplicateTabAction->setText(tr("Duplicate Tab"));
	mDuplicateTabAction->setShortcut(Qt::ALT | Qt::Key_C);
	connect(mDuplicateTabAction, &QAction::triggered, mCaptureHandler, &ICaptureHandler::duplicateTab);

	mCloseSavedTabsAction->setText(tr("Close Saved Tabs"));
	mCloseSavedTabsAction->setShortcut(Qt::CTRL | Qt::SHIFT | Qt::Key_W);
	connect(mCloseSavedTabsAction, &QAction::triggered, mCaptureHandler, &ICaptureHandler::closeSavedTabs);

	mCloseAllTabsAction->setText(tr("Close All Tabs"));
	connect(mCloseAllTabsAction, &QAction::triggered, mCaptureHandler, &ICaptureHandler::closeAllTabs);

	mActionsMenu->setTitle(tr("Actions"));
	mActionsMenu->setIcon(iconLoader->loadForTheme(QLatin1String("action")));
	connect(mActionsMenu, &ActionsMenu::triggered, this, &MainWindow::actionTriggered);

	mOcrAction->setText(tr("OCR"));
	connect(mOcrAction, &QAction::triggered, this, &MainWindow::showOcrWindow);

	auto menu = menuBar()->addMenu(tr("&File"));
	menu->addAction(mToolBar->newCaptureAction());
	menu->addAction(mRepeatLastCaptureAction);
	menu->addSeparator();
	menu->addMenu(mActionsMenu);
	menu->addSeparator();
	menu->addAction(mOpenImageAction);
	menu->addMenu(mRecentImagesMenu);
	menu->addAction(mToolBar->saveAction());
	menu->addAction(mSaveAsAction);
	menu->addAction(mSaveAllAction);
	menu->addAction(mUploadAction);
	menu->addSeparator();
	menu->addAction(mPrintAction);
	menu->addAction(mPrintPreviewAction);
	menu->addSeparator();
	menu->addAction(mCloseWindowAction);
	menu->addAction(mQuitAction);
	menu = menuBar()->addMenu(tr("&Edit"));
	menu->addAction(mToolBar->undoAction());
	menu->addAction(mToolBar->redoAction());
	menu->addSeparator();
	menu->addAction(mSelectAllAction);
	menu->addAction(mSelectAreaAction);
	menu->addSeparator();
	menu->addAction(mCutSelectionAction);
	menu->addAction(mToolBar->copyToClipboardAction());
	menu->addAction(mPasteAction);
	menu->addAction(mPasteEmbeddedAction);
	menu->addSeparator();
	menu->addAction(mCopyAsDataUriAction);
	menu->addAction(mCopyPathAction);
	menu->addAction(mRenameAction);
	menu->addSeparator();
	menu->addAction(mToolBar->cropAction());
	menu->addAction(mScaleAction);
	menu->addAction(mRotateAction);
	menu->addAction(mRemoveStripAction);
	menu->addAction(mAddWatermarkAction);
	menu->addSeparator();
	menu->addAction(mDuplicateTabAction);
	menu->addAction(mCloseSavedTabsAction);
	menu->addAction(mCloseAllTabsAction);
	menu->addSeparator();
	menu->addAction(mRemoveImageAction);
	menu = menuBar()->addMenu(tr("&View"));
	menu->addAction(mOpenDirectoryAction);
	menu->addAction(mToggleDocksAction);
	menu->addAction(mModifyCanvasAction);
	menu = menuBar()->addMenu(tr("&Options"));
	menu->addAction(mPinAction);
	menu->addAction(mOcrAction);
	menu->addAction(mSettingsAction);
	menu = menuBar()->addMenu(tr("&Help"));
	menu->addAction(mAboutAction);

	addToolBar(mToolBar);

	if(mConfig->useTrayIcon()) {
		connect(mTrayIcon, &TrayIcon::showEditorTriggered, [this](){ mVisibilityHandler->enforceVisible(); });
		mTrayIcon->setCaptureActions(mToolBar->captureActions());
		mTrayIcon->setRepeatLastCaptureAction(mRepeatLastCaptureAction);
		mTrayIcon->setOpenAction(mOpenImageAction);
		mTrayIcon->setSaveAction(mToolBar->saveAction());
		mTrayIcon->setPasteAction(mPasteAction);
		mTrayIcon->setCopyAction(mToolBar->copyToClipboardAction());
		mTrayIcon->setUploadAction(mUploadAction);
		mTrayIcon->setQuitAction(mQuitAction);
		mTrayIcon->setActionsMenu(mActionsMenu);
		mTrayIcon->setEnabled(true);
	}

	setCentralWidget(mImageAnnotator->widget());
}

void MainWindow::copyCaptureToClipboard()
{
	mCaptureHandler->copy();
}

void MainWindow::copyClicked()
{
	if (mImageAnnotator->hasSelection()) {
		mClipboard->setImage(mImageAnnotator->selectedImage());
	} else {
		copyCaptureToClipboard();
	}
}

void MainWindow::cutSelection()
{
	if (mImageAnnotator->hasSelection()) {
		mClipboard->setImage(mImageAnnotator->selectedImage());
		mImageAnnotator->eraseSelection();
	}
}

void MainWindow::setupEditorHotKeys()
{
	mToolBar->setCopyShortcut(mConfig->copyHotKey());
	mCutSelectionAction->setShortcut(mConfig->cutHotKey());
	mPasteAction->setShortcut(mConfig->pasteHotKey());
	mPasteEmbeddedAction->setShortcut(mConfig->pasteEmbeddedHotKey());
	mSelectAllAction->setShortcut(mConfig->selectAllHotKey());
	mSelectAreaAction->setShortcut(mConfig->selectAreaHotKey());
}

QList<QKeySequence> MainWindow::reservedShortcuts() const
{
	const QList<QAction *> configurableActions = { mToolBar->copyToClipboardAction(), mCutSelectionAction, mPasteAction,
			mPasteEmbeddedAction, mSelectAllAction, mSelectAreaAction };

	QList<QKeySequence> shortcuts;
	for (auto action : findChildren<QAction *>()) {
		if (!configurableActions.contains(action) && !shortcuts.contains(action->shortcut())) {
			shortcuts.append(action->shortcut());
		}
	}
	return shortcuts;
}

void MainWindow::upload()
{
	auto image = mCaptureHandler->image();
	UploadOperation operation(image, mUploadHandler, mConfig, mDependencyInjector->get<IMessageBoxService>());
	operation.execute();
}

void MainWindow::copyAsDataUri()
{
	auto image = mCaptureHandler->image();
	CopyAsDataUriOperation operation(image, mClipboard, mNotificationService, mConfig);
	operation.execute();
}

void MainWindow::printClicked()
{
	auto image = mCaptureHandler->image();
	mCapturePrinter->print(image);
}

void MainWindow::printPreviewClicked()
{
	auto image = mCaptureHandler->image();
	mCapturePrinter->printPreview(image);
}

void MainWindow::showOpenImageDialog()
{
	auto title = tr("Open Images");
	auto directory = mSavePathProvider->saveDirectory();
	auto filter = tr("Image Files") + FileDialogFilterHelper::ImageFilesImport();
	auto pathList = mFileDialogService->getOpenFileNames(this, title, directory, filter);

	for (const auto &path : pathList) {
		loadImageFromFile(path);
	}
}

void MainWindow::setupImageAnnotator()
{
	mImageAnnotator->setSaveToolSelection(mConfig->rememberToolSelection());
	mImageAnnotator->setSmoothFactor(mConfig->smoothFactor());
	mImageAnnotator->setSmoothPathEnabled(mConfig->smoothPathEnabled());
	mImageAnnotator->setSwitchToSelectToolAfterDrawingItem(mConfig->switchToSelectToolAfterDrawingItem());
	mImageAnnotator->setSelectItemAfterDrawing(mConfig->selectItemAfterDrawing());
	mImageAnnotator->setNumberToolSeedChangeUpdatesAllItems(mConfig->numberToolSeedChangeUpdatesAllItems());
	mImageAnnotator->setStickers(mConfig->stickerPaths(), mConfig->useDefaultSticker());
	mImageAnnotator->setCanvasColor(mConfig->canvasColor());
	mImageAnnotator->setControlsWidgetVisible(mConfig->isControlsWidgetVisible());
}

void MainWindow::captureDelayChanged(int delay)
{
	mConfig->setCaptureDelay(delay * 1000);
}

void MainWindow::addWatermark()
{
	AddWatermarkOperation operation(mImageAnnotator, mConfig);
	operation.execute();
}

void MainWindow::showDialog(const std::function<void ()>& showDialogMethod)
{
	mGlobalHotKeyHandler->setEnabled(false);
	showDialogMethod();
	mGlobalHotKeyHandler->setEnabled(true);
}

void MainWindow::showSettingsDialog()
{
	showDialog([&](){
		SettingsDialog settingsDialog(
				mImageGrabber->supportedCaptureModes(),
				mConfig,
				mDependencyInjector->get<IScaledSizeProvider>(),
				mDependencyInjector->get<IDirectoryPathProvider>(),
				mDependencyInjector->get<IFileDialogService>(),
				mDependencyInjector->get<IPlatformChecker>(),
				mDependencyInjector->get<IPluginFinder>(),
				reservedShortcuts(),
				this);
		settingsDialog.exec();
	});
}

void MainWindow::showAboutDialog()
{
	showDialog([&](){
		AboutDialog aboutDialog(this);
		aboutDialog.exec();
	});
}

void MainWindow::showScaleDialog()
{
	showDialog([&](){
		mImageAnnotator->showScaler();
	});
}

void MainWindow::showRotateDialog()
{
	showDialog([&](){
		mImageAnnotator->showRotator();
	});
}

void MainWindow::pasteFromClipboard()
{
	auto pixmap = mClipboard->pixmap();

	if (mClipboard->url().isNull()) {
		loadImageFromPixmap(pixmap);
	} else if (!pixmap.isNull()) {
		CaptureFromFileDto captureDto(pixmap, mClipboard->url());
		processImage(captureDto);
	}
}

void MainWindow::pasteEmbeddedFromClipboard()
{
	auto pixmap = mClipboard->pixmap();
	mCaptureHandler->insertImageItem({}, pixmap);
}

void MainWindow::saveClicked()
{
	mCaptureHandler->save();
}

void MainWindow::saveAsClicked()
{
	mCaptureHandler->saveAs();
}

void MainWindow::saveAllClicked()
{
	mCaptureHandler->saveAll();
}

void MainWindow::loadImageFromFile(const QString &path)
{
	LoadImageFromFileOperation operation(
			path,
			this,
			mNotificationService,
			mDependencyInjector->get<IRecentImageService>(),
			mDependencyInjector->get<IFileService>(),
			mConfig);
	operation.execute();
}

void MainWindow::loadImageFromPixmap(const QPixmap &pixmap)
{
	if (!pixmap.isNull()) {
		CaptureDto captureDto(pixmap);
		processImage(captureDto);
	} else {
		qWarning("Provided pixmap is not valid.");
	}
}

void MainWindow::sessionFinished()
{
	mSessionManagerRequestedQuit = true;
}

void MainWindow::captureCanceled()
{
	mLastCapture.canceled();
	mVisibilityHandler->restoreState();
}

void MainWindow::uploadFinished(const UploadResult &result)
{
	HandleUploadResultOperation handleUploadResponseOperation(result, mNotificationService, mClipboard, mDependencyInjector->get<IDesktopService>(), mConfig);
	handleUploadResponseOperation.execute();
}

void MainWindow::captureEmpty()
{
	setEnablements(false);
	mWindowResizer->resetAndResize();

	if (isWindowMaximized()) {
		mResizeOnNormalize = true;
	}
}

void MainWindow::showPinWindow()
{
	mPinWindowHandler->add(QPixmap::fromImage(mCaptureHandler->image()));
}

void MainWindow::actionTriggered(const Action &action)
{
	if(action.isCaptureEnabled() && !mCaptureHandler->canTakeNew()){
		return;
	}

	mActionProcessor->process(action);
}

void MainWindow::showAfterAction(bool minimized)
{
	if (minimized && mTrayIcon->isVisible()) {
		mVisibilityHandler->hide();
	} else if (minimized) {
		mVisibilityHandler->minimize();
		mVisibilityHandler->restoreState();
	} else {
		mVisibilityHandler->restoreState();
	}

	mWindowResizer->resize();
}

void MainWindow::showOcrWindow()
{
	mOcrWindowHandler->add(QPixmap::fromImage(mCaptureHandler->image()));
}

void MainWindow::repeatLastCapture()
{
	if(!mCaptureHandler->canTakeNew()){
		return;
	}

	auto captureMode = mLastCapture.repeatMode(mImageGrabber->supportedCaptureModes(), !mConfig->lastRectArea().isNull());
	capture(captureMode, mLastCapture.captureCursor(), mLastCapture.delay());
}

void MainWindow::hotKeyRegistrationFailed(const QStringList &hotKeys)
{
	auto title = tr("Global HotKeys not available");
	auto message = tr("Already in use by the system or another application: %1").arg(hotKeys.join(QLatin1String(", ")));
	NotifyOperation operation(title, message, NotificationTypes::Warning, mNotificationService, mConfig);
	operation.execute();
}
