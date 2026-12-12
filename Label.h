#pragma  once
#include "View.h"

typedef struct Label {
	View* base;
	char *text;

} Label ;


Label *label_init(char *name, char *text);
