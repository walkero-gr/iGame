#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "iGameExtern.h"
#include "strfuncs.h"
#include "funcs.h"
#include "fsfuncs.h"
#include "genresList.h"
#include "iGameGUI.h"

struct ObjApp *app;
static int failed;
static const char *open_name;
static int line_index;
static char recorded_genre[64];

igame_settings *igameHostLoadSettings(const char *filename);

static void expect(const char *name, int cond)
{
	if (cond) {
		printf("PASS %s\n", name);
		return;
	}
	printf("FAIL %s\n", name);
	failed++;
}

BPTR Lock(const char *n, LONG m)
{
	(void)n;
	(void)m;
	return 1;
}

void UnLock(BPTR l)
{
	(void)l;
}

BPTR Open(const char *n, LONG m)
{
	(void)m;
	open_name = n;
	line_index = 0;
	return 1;
}

void Close(BPTR f)
{
	(void)f;
}

char *FGets(BPTR f, char *b, unsigned long s)
{
	const char *line = NULL;
	(void)f;
	if (open_name && strstr(open_name, "genres") != NULL) {
		if (line_index == 0)
			line = "Adventure";
	} else if (line_index == 0) {
		line = "hide_side_panel=1\n";
	} else if (line_index == 1) {
		line = "screenshot_width=320";
	}
	line_index++;
	if (line == NULL)
		return NULL;
	snprintf(b, s, "%s", line);
	return b;
}

static char *tool_slave = "SLAVE=game.slave";
static char *tool_hex = "C1=$10000";
static char *tool_text = "BUTTONWAIT=YES";
static char huge_tool[1200];
static int use_huge_tooltype;
static char *tools[4];
static int execute_calls;

struct DiskObject *GetDiskObjectNew(const char *n)
{
	static struct DiskObject disk;
	(void)n;
	if (use_huge_tooltype)
	{
		memset(huge_tool, 'A', sizeof(huge_tool) - 1);
		huge_tool[0] = 'X';
		huge_tool[1] = '=';
		huge_tool[sizeof(huge_tool) - 1] = '\0';
		tools[0] = huge_tool;
		tools[1] = NULL;
	}
	else
	{
		tools[0] = tool_slave;
		tools[1] = tool_hex;
		tools[2] = tool_text;
		tools[3] = NULL;
	}
	disk.do_ToolTypes = tools;
	return &disk;
}

int Execute(const char *command, int input, int output)
{
	(void)input;
	(void)output;
	execute_calls++;
	printf("EXECUTE %s\n", command);
	return 1;
}

void FreeDiskObject(struct DiskObject *d)
{
	(void)d;
}

genresList *addGenreInList(const char *title)
{
	snprintf(recorded_genre, sizeof(recorded_genre), "%s", title);
	return NULL;
}

static int amiga_percent_d(int value)
{
	return (int)((unsigned int)value >> 16);
}

int main(void)
{
	char *cut;
	char command[256];
	igame_settings *settings;

	printf("validation=host-source\n");
	printf("native-apolloos-runtime=not-executed\n");

	cut = substring("A", 0, -6);
	expect("short-substring", cut != NULL && cut[0] == '\0');
	free(cut);
	cut = substring("DH0:Game.slave", 0, -6);
	expect("strip-slave", cut != NULL && strcmp(cut, "DH0:Game") == 0);
	free(cut);

	expect("bare-dollar", hex2dec("$") == 0);
	expect("hex-65536", hex2dec("$10000") == 65536);
	expect("amiga-count-high-half", amiga_percent_d(3) == 0);
	expect("amiga-hex-high-half", amiga_percent_d(0x10000) == 1);

	settings = igameHostLoadSettings("igame.prefs");
	expect("settings-width", settings != NULL && settings->screenshot_width == 320);
	expect("settings-panel", settings != NULL && settings->hide_side_panel == 1);

	recorded_genre[0] = '\0';
	loadGenresFromFile();
	expect("genre-intact", strcmp(recorded_genre, "Adventure") == 0);

	command[0] = '\0';
	IconBase = (struct Library *)1;
	execute_calls = 0;
	expect("whd-runs", executePreparedWhdload("Game.info", command, (int)sizeof(command)) == TRUE);
	expect("whd-executed", execute_calls == 1);
	expect("whd-hex", strstr(command, "C1=65536") != NULL);
	expect("whd-quotes", strstr(command, "BUTTONWAIT=\"YES\"") != NULL);
	expect("whd-slave", strstr(command, "SLAVE=\"game.slave\"") != NULL);
	printf("command=%s\n", command);

	execute_calls = 0;
	use_huge_tooltype = 1;
	command[0] = 'X';
	expect("tooltypes-do-not-fit", executePreparedWhdload("Game.info", command, (int)sizeof(command)) == FALSE);
	expect("tooltypes-not-executed", execute_calls == 0 && command[0] == '\0');

	use_huge_tooltype = 0;
	execute_calls = 0;
	command[0] = 'X';
	expect("command-does-not-fit", executePreparedWhdload("Game.info", command, 16) == FALSE);
	expect("command-not-executed", execute_calls == 0 && command[0] == '\0');

	printf("failed=%d\n", failed);
	fflush(stdout);
	return failed == 0 ? 0 : 1;
}
