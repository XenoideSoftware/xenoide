
#include "MainWindowQt.h"

#include "FolderBrowserQt.h"
#include "DocumentManagerMdiQt.h"
#include "XeCodeEditor.h"

#include <QCloseEvent>
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QMessageBox>
#include <QMenuBar>
#include <QFileDialog>
#include <functional>
#include <iostream>
#include <vector>
#include <format>

namespace xenoide {
    const char *appTitle = "Xenoide";

    MainWindowQt::MainWindowQt() {
        updateWindowTitle();

        initFileMenu();
        initEditMenu();
        initHelpMenu();

        // Folder Browser
        const auto areas = QFlags<Qt::DockWidgetArea>(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
        folderBrowserDock = new QDockWidget("Folder Browser", this);
        folderBrowser = new FolderBrowserQt(folderBrowserDock);

        folderBrowserDock->setAllowedAreas(areas);
        folderBrowserDock->setWidget(folderBrowser);
        this->addDockWidget(Qt::LeftDockWidgetArea, folderBrowserDock);

        // Document Manager
        documentManager = new DocumentManagerMdiQt(this);

        setCentralWidget(documentManager);
    }

    void MainWindowQt::initFileMenu() {
        QMenu* menu = menuBar()->addMenu(tr("&File"));

        documentNewAction = menu->addAction(tr("&New"), this, &MainWindowQt::documentNew);
        documentNewAction->setShortcuts(QKeySequence::New);
        documentNewAction->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::DocumentNew));

        menu->addSeparator();
        documentOpenAction = menu->addAction(tr("&Open ..."), this, &MainWindowQt::documentOpen);
        documentOpenAction->setShortcuts(QKeySequence::Open);
        documentOpenAction->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::DocumentOpen));

        menu->addSeparator();
        documentSaveAction = menu->addAction(tr("&Save"), this, &MainWindowQt::documentSave);
        documentSaveAction->setShortcuts(QKeySequence::Save);
        documentSaveAction->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::DocumentSave));

        documentSaveAsAction = menu->addAction(tr("&Save As ..."), this, &MainWindowQt::documentSaveAs);
        documentSaveAsAction->setShortcuts(QKeySequence::SaveAs);
        documentSaveAsAction->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::DocumentSaveAs));

        menu->addSeparator();
        applicationExitAction = menu->addAction(tr("E&xit"), this, &QWidget::close);
        applicationExitAction->setShortcuts(QKeySequence::Quit);
        applicationExitAction->setMenuRole(QAction::QuitRole);
    }
    

    void MainWindowQt::initEditMenu() {
        QMenu* menu = menuBar()->addMenu(tr("&Edit"));

        editCutAction = menu->addAction(tr("&Cut"), this, &MainWindowQt::editCut);
        editCutAction->setShortcuts(QKeySequence::Cut);
        editCutAction->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::EditCut));

        editCopyAction = menu->addAction(tr("C&opy"), this, &MainWindowQt::editCopy);
        editCopyAction->setShortcuts(QKeySequence::Copy);
        editCopyAction->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::EditCopy));

        editPasteAction = menu->addAction(tr("&Paste"), this, &MainWindowQt::editPaste);
        editPasteAction->setShortcuts(QKeySequence::Paste);
        editPasteAction->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::EditPaste));
    }

    void MainWindowQt::initHelpMenu() {

    }

    void MainWindowQt::documentNew() {
        auto documentHost = documentManager->appendDocumentWindow();

        documentHost->setWidget(new XeCodeEditor());
        documentHost->show();
    }

    void MainWindowQt::documentOpen() {
        QFileDialog dialog(this);

        dialog.setFileMode(QFileDialog::ExistingFile);
        
        if (dialog.exec()) {
            QString fileName = dialog.selectedFiles()[0];

            documentManager->appendDocumentWindow()->show();
        }
    }

    void MainWindowQt::documentSave() {

    }

    void MainWindowQt::documentSaveAs() {

    }

    void MainWindowQt::editCut() {

    }

    void MainWindowQt::editCopy() {

    }

    void MainWindowQt::editPaste() {

    }

    QAction *MainWindowQt::createAction(const QString &text, const std::optional<QKeySequence> &keySequence) {
        auto action = new QAction(text, this);

        if (keySequence.has_value()) {
            action->setShortcut(keySequence.value());
        }

        return action;
    }

    void MainWindowQt::updateWindowTitle() {
        const std::string documentTitle = "main.cpp";

        setWindowTitle((std::string{appTitle} + " - " + documentTitle).c_str());
    }

    QMessageBox::StandardButton MainWindowQt::askForSavingChanges() {
        constexpr auto buttons = QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel;
        const std::string text = std::format("File {} has unsaved changed. Do you want to save it now?", "document.computeFileTitle()");

        return QMessageBox::question(this, appTitle, text.c_str(), buttons);
    }

    std::optional<std::filesystem::path> MainWindowQt::pickFile(const FileDialogType &type) {

        

        return "";
    }

    std::optional<std::filesystem::path> MainWindowQt::pickFolder() {
        return "";
    }

    CloseCheckResult MainWindowQt::checkIfCanCloseDocument() {

        return CloseCheckResult::CanClose;
    }

    void MainWindowQt::closeEvent(QCloseEvent *evt) {
        if (checkIfCanCloseDocument() == CloseCheckResult::CanClose) {
            close();
        }
    }
} // namespace xenoide
