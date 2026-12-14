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
static int use_many_tooltypes;
static char many_names[300][2];
static char *many_list[302];
static char *tools[4];
static int execute_calls;
static int exnext_calls;
static int easy_requests;

void igameHostLaunchSlave(slavesList *node);
extern igame_settings *current_settings;

struct DiskObject *GetDiskObjectNew(const char *n)
{
	static struct DiskObject disk;
	(void)n;
	if (use_many_tooltypes)
	{
		int i;
		many_list[0] = tool_slave;
		for (i = 0; i < 300; i++)
		{
			many_names[i][0] = 'A';
			many_names[i][1] = '\0';
			many_list[i + 1] = many_names[i];
		}
		many_list[301] = NULL;
		disk.do_ToolTypes = many_list;
		return &disk;
	}
	if (use_huge_tooltype)
	{
		memset(huge_tool, 'A', sizeof(huge_tool) - 1);
		huge_tool[0] = 'X';
		huge_tool[1] = '=';
		huge_tool[sizeof(huge_tool) - 1] = '\0';
		tools[0] = tool_slave;
		tools[1] = huge_tool;
		tools[2] = NULL;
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

int Examine(BPTR lock, struct FileInfoBlock *info)
{
	(void)lock;
	if (info != NULL)
		snprintf(info->fib_FileName, sizeof(info->fib_FileName), "game.slave");
	return 1;
}

int ExNext(BPTR lock, struct FileInfoBlock *info)
{
	(void)lock;
	if (exnext_calls++ > 0 || info == NULL)
		return 0;
	info->fib_DirEntryType = -1;
	snprintf(info->fib_FileName, sizeof(info->fib_FileName), "game.info");
	return 1;
}

int NameFromLock(BPTR lock, char *buffer, long size)
{
	(void)lock;
	if (buffer == NULL || size <= 0)
		return 0;
	snprintf(buffer, (size_t)size, "DH0:Games/game.info");
	return 1;
}

char *FindToolType(char **tooltypes, const char *name)
{
	size_t length;
	if (tooltypes == NULL || name == NULL)
		return NULL;
	length = strlen(name);
	for (; *tooltypes != NULL; tooltypes++)
	{
		if (strncmp(*tooltypes, name, length) == 0 && (*tooltypes)[length] == '=')
			return *tooltypes + length + 1;
	}
	return NULL;
}

int MatchToolValue(const char *value, const char *name)
{
	return value != NULL && name != NULL && strcmp(value, name) == 0;
}

int EasyRequest(void *window, void *easy, void *idcmp)
{
	(void)window;
	(void)easy;
	(void)idcmp;
	easy_requests++;
	return 1;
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

	{
		char collected[1024];
		char **parts;
		int count = 0;
		int index;
		char *long_token = malloc(5000);
		collected[0] = '\0';
		for (index = 0; index < 300; index++)
			strcat(collected, "A\n");
		expect("many-tokens-fit", strlen(collected) <= sizeof(collected) && strlen(collected) > 256);
		parts = my_split(collected, "\n");
		while (parts != NULL && parts[count] != NULL)
			count++;
		expect("many-tokens", parts != NULL && count > 256);
		if (parts != NULL)
		{
			for (index = 0; parts[index] != NULL; index++)
				free(parts[index]);
			free(parts);
		}
		memset(long_token, 'B', 4999);
		long_token[4999] = '\0';
		parts = my_split(long_token, "\n");
		expect("long-token", parts != NULL && parts[0] != NULL && strlen(parts[0]) == 4999 && parts[1] == NULL);
		if (parts != NULL)
		{
			free(parts[0]);
			free(parts);
		}
		free(long_token);
		expect("split-null", my_split(NULL, "\n") == NULL);
		parts = my_split("abc", "");
		expect("split-empty-separator", parts != NULL && parts[0] != NULL && strcmp(parts[0], "abc") == 0 && parts[1] == NULL);
		if (parts != NULL)
		{
			free(parts[0]);
			free(parts);
		}
	}

	use_many_tooltypes = 1;
	execute_calls = 0;
	command[0] = 'X';
	expect("many-tooltypes-collected", executePreparedWhdload("Game.info", command, (int)sizeof(command)) == FALSE);
	expect("many-tooltypes-not-executed", execute_calls == 0 && command[0] == '\0');

	if (current_settings != NULL)
		current_settings->save_stats_on_exit = TRUE;
	{
		slavesList node;
		memset(&node, 0, sizeof(node));
		snprintf(node.path, sizeof(node.path), "DH0:Games/game.slave");
		exnext_calls = 0;
		execute_calls = 0;
		easy_requests = 0;
		igameHostLaunchSlave(&node);
		expect("launch-many-not-played", node.times_played == 0 && node.last_played == 0);
		expect("launch-many-not-executed", execute_calls == 0 && easy_requests == 1);

		use_many_tooltypes = 0;
		use_huge_tooltype = 1;
		memset(&node, 0, sizeof(node));
		snprintf(node.path, sizeof(node.path), "DH0:Games/game.slave");
		exnext_calls = 0;
		execute_calls = 0;
		easy_requests = 0;
		igameHostLaunchSlave(&node);
		expect("launch-overflow-not-played", node.times_played == 0 && node.last_played == 0);
		expect("launch-overflow-not-executed", execute_calls == 0 && easy_requests == 1);

		use_huge_tooltype = 0;
		memset(&node, 0, sizeof(node));
		snprintf(node.path, sizeof(node.path), "DH0:Games/game.slave");
		exnext_calls = 0;
		execute_calls = 0;
		easy_requests = 0;
		igameHostLaunchSlave(&node);
		expect("launch-prepared", node.times_played == 1 && node.last_played == 1);
		expect("launch-executed", execute_calls == 1);
	}

	printf("failed=%d\n", failed);
	fflush(stdout);
	return failed == 0 ? 0 : 1;
}
