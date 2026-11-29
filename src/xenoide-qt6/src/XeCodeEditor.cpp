
#include "XeCodeEditor.h"

#include <QPlainTextEdit>

namespace xenoide {
	XeCodeEditor::XeCodeEditor() : XeCodeEditor(nullptr) {}

	XeCodeEditor::XeCodeEditor(QWidget* parent) : QWidget(parent) {
		auto* editor = new QPlainTextEdit(this);

        QFont font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        font.setPointSize(10);
        editor->setFont(font);

        // Code-editor behaviour
        editor->setLineWrapMode(QPlainTextEdit::NoWrap);
        editor->setTabStopDistance(4 * QFontMetricsF(font).horizontalAdvance(' '));
        editor->setWordWrapMode(QTextOption::NoWrap);
        editor->setFrameShape(QFrame::NoFrame);       // looks cleaner in tabbed mode
        editor->setCenterOnScroll(false);
	}
}
