#include <stdio.h>
#include <string.h>
#include "strfuncs.h"

int main(void)
{
	char **table = my_split("BUTTONWAIT=YES", "\n");
	char *buf = table[0];
	char **tmpTbl = my_split(buf, "=");

	printf("validation=host-source\n");
	printf("native-apolloos-runtime=not-executed\n");
	printf("before sprintf into the split token\n");
	sprintf(buf, "%s=\"%s\"", tmpTbl[0], tmpTbl[1]);
	printf("after=%s\n", buf);
	return 0;
}
