#pragma  once
#include "View.h"


typedef struct Button {
	View base;

	void (* on_click)(void);
} Button ;


Button *button_init(char *title);
