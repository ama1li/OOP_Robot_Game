#ifndef STANDARD_VISUALIZATION_H_
#define STANDARD_VISUALIZATION_H_

#include <ostream>
#include "visual_style.h"

class StandardVisualization {
public:
	VisualStyle Create(std::ostream&) const {
		return VisualStyle();
	}
};

#endif
