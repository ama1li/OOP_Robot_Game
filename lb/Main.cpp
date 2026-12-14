#include <iostream>
#include "console_color_support.h"
#include "game_application.h"
int main() {
	ConsoleColorSupport colors;
	colors.EnableColors();
	GameApplication application(std::cin, std::cout);
	application.Run();
	return 0;
}
