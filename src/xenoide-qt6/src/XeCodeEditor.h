
#pragma once 

#include <QWidget>

namespace xenoide {
	/**
	 * Basic code text editor
	 */
	class XeCodeEditor : public QWidget {
		Q_OBJECT

	public:
		XeCodeEditor();

		XeCodeEditor(QWidget* parent);
	};
}
