
#pragma once

#include <QMdiSubWindow>
#include <QCloseEvent>

namespace xenoide {
    class XeCodeEditor;
    class DocumentMdiSubWindowQt : public QMdiSubWindow {
        Q_OBJECT

    public:
        explicit DocumentMdiSubWindowQt();

        ~DocumentMdiSubWindowQt() final = default;

        void closeEvent(QCloseEvent *evt) override;

    signals:
        void closeRequested(DocumentMdiSubWindowQt *documentWindow, QCloseEvent *evt);

        void contextMenuRequested(DocumentMdiSubWindowQt *documentWindow);

    private:
        void setupContextMenu();
    };
} // namespace xenoide
 