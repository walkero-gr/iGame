#include "host-prefix.h"
#include "iGame_strings.h"

struct Library *IconBase;
struct Library *WorkbenchBase;
struct Library *LocaleBase;
struct Catalog *Catalog;
struct iGame_ArrayType iGame_Array[1];

void *AllocVec(unsigned long size, unsigned long flags)
{
	(void)flags;
	return calloc(1, size ? size : 1);
}

void FreeVec(void *p)
{
	free(p);
}

BPTR CurrentDir(BPTR l) { (void)l; return 0; }
int Examine(BPTR l, struct FileInfoBlock *f) { (void)l; (void)f; return 0; }
int ExNext(BPTR l, struct FileInfoBlock *f) { (void)l; (void)f; return 0; }
struct DiskObject *GetIconTags(const char *n, ...) { (void)n; return 0; }
int PutIconTags(const char *n, struct DiskObject *d, ...) { (void)n; (void)d; return 0; }
char *FindToolType(char **t, const char *n) { (void)t; (void)n; return 0; }
int MatchToolValue(const char *v, const char *n) { (void)v; (void)n; return 0; }
char *GetCatalogStr(void *c, long id, char *d) { (void)c; (void)id; return d; }
