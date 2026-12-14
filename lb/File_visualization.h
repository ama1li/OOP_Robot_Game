#ifndef FILE_VISUALIZATION_H_
#define FILE_VISUALIZATION_H_

#include <ostream>
#include "visual_style.h"

class FileVisualization {
public:
	VisualStyle Create(std::ostream& output) const {
		VisualStyle style;
		if (!style.Load("visualization.txt")) {
			output << "Invalid visualization file. Default visualization used.\n";
		}
		return style;
	}
};

#endif
