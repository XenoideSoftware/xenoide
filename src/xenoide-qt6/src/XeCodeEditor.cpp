
#include "XeCodeEditor.h"

#include <QPlainTextEdit>
#include <QGridLayout>

namespace xenoide {
	XeCodeEditor::XeCodeEditor() : XeCodeEditor(nullptr) {}

	XeCodeEditor::XeCodeEditor(QWidget* parent) : QWidget(parent) {
        QFont font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        font.setPointSize(10);

        // TODO: Replace with Scintilla. 
        // Using a QPlainTextEdit widget to provide a basic text editor
		auto* editor = new QPlainTextEdit(this);
        editor->setFont(font);
        editor->setLineWrapMode(QPlainTextEdit::NoWrap);
        editor->setTabStopDistance(4 * QFontMetricsF(font).horizontalAdvance(' '));
        editor->setWordWrapMode(QTextOption::NoWrap);
        editor->setFrameShape(QFrame::NoFrame);
        editor->setCenterOnScroll(false);

        // makes the widget to use the whole parent are, without margins
        auto layout = new QGridLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(editor);
        setLayout(layout);
	}
}
