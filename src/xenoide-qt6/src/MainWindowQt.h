
#pragma once

#ifndef __XENOIDE_UI_QT5_MAINWINDOW_HPP__
#define __XENOIDE_UI_QT5_MAINWINDOW_HPP__

#include <map>

#include <QMainWindow>
#include <QDockWidget>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QMessageBox>

#include "XeCodeEditor.h"

#include <filesystem>

namespace xenoide {
    enum class FileDialogType {
        OpenFile,
        SaveFile
    };

    enum class CloseCheckResult { Cancelled, CanClose };

    class FolderBrowserQt;
    class DocumentManagerMdiQt;
    class MainWindowQt : public QMainWindow {
        Q_OBJECT;

    public:
        explicit MainWindowQt();

    private:
        void initFileMenu();

        void initEditMenu();

        void initHelpMenu();

        void closeEvent(QCloseEvent *evt) override;

        void setupMenuBar();

        void updateWindowTitle();

        QAction *createAction(const QString &text, const std::optional<QKeySequence> &keySequence = {});

        QMessageBox::StandardButton askForSavingChanges();

        std::optional<std::filesystem::path> pickFile(const FileDialogType &type);

        std::optional<std::filesystem::path> pickFolder();

        void documentNew();

        void documentOpen();

        void documentSave();

        void documentSaveAs();

        void editCut();

        void editCopy();

        void editPaste();

        CloseCheckResult checkIfCanCloseDocument();

        QAction *documentNewAction = nullptr;
        QAction *documentOpenAction = nullptr;
        QAction* folderOpenAction = nullptr;
        QAction *documentSaveAction = nullptr;
        QAction *documentSaveAsAction = nullptr;
        QAction *applicationExitAction = nullptr;
        
        QAction* editCutAction = nullptr;
        QAction* editCopyAction = nullptr;
        QAction* editPasteAction = nullptr;

        QDockWidget *folderBrowserDock;
        DocumentManagerMdiQt* documentManager;
        FolderBrowserQt *folderBrowser;
    };
} // namespace xenoide

#endif
