#ifndef IGAME_HOST_PREFIX_H
#define IGAME_HOST_PREFIX_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long ULONG;
typedef long LONG;
typedef unsigned int UWORD;
typedef int WORD;
typedef unsigned char UBYTE;
typedef char BYTE;
typedef char *STRPTR;
typedef const char *CONST_STRPTR;
typedef void *APTR;
typedef ULONG IPTR;
typedef int BOOL;
typedef LONG BPTR;
typedef unsigned char *PLANEPTR;

#define TRUE 1
#define FALSE 0

#define TAG_DONE 0
#define TAG_USER 0
#define MEMF_CLEAR 0x10000
#define MEMF_PUBLIC 1
#define SHARED_LOCK -2
#define MODE_OLDFILE 1005
#define MODE_NEWFILE 1006
#define OFFSET_BEGINNING -1
#define DOSTRUE -1
#define NM_TITLE 1
#define NM_ITEM 2
#define TICK 1
#define END 0

struct Node { struct Node *ln_Succ; char *ln_Name; };
struct List { struct Node *lh_Head; };
struct Library { UWORD lib_Version; };
struct MsgPort { int pad; };
struct EasyStruct { ULONG es_StructSize; ULONG es_Flags; UBYTE *es_Title; UBYTE *es_TextFormat; UBYTE *es_GadgetFormat; };
#define Child 0
#define End 0
#define GuigfxObject 0
#define HGroup 0
#define JPF_BUTTON_RED 0
#define JPF_JOY_DOWN 0
#define JPF_JOY_LEFT 0
#define JPF_JOY_RIGHT 0
#define JPF_JOY_UP 0
#define JP_TYPE_GAMECTLR 0
#define JP_TYPE_JOYSTK 0
#define JP_TYPE_MASK 0
#define JP_TYPE_MOUSE 0
#define JP_TYPE_NOTAVAIL 0
#define JP_TYPE_UNKNOWN 0
#define MUIA_Cycle_Entries 0
#define MUIA_Dtpic_Name 0
#define MUIA_FixHeight 0
#define MUIA_FixWidth 0
#define MUIA_Frame 0
#define MUIA_Group_ChildList 0
#define MUIA_Group_Spacing 0
#define MUIA_Guigfx_FileName 0
#define MUIA_Guigfx_Quality 0
#define MUIA_Guigfx_ScaleMode 0
#define MUIA_Guigfx_Transparency 0
#define MUIA_List_Active 0
#define MUIA_List_Quiet 0
#define MUIA_NList_Active 0
#define MUIA_String_Integer 0
#define MUIA_Urltext_Url 0
#define MUIV_Frame_ImageButton 0
#define MUIV_Guigfx_Quality_Best 0
#define MUIV_List_Active_Top 0
#define MUIV_NList_Active_Down 0
#define MUIV_NList_Active_Top 0
#define MUIV_NList_Active_Up 0
#define NISMF_KEEPASPECT_PICTURE 0
#define NISMF_SCALEFREE 0
struct DateStamp { LONG ds_Days; LONG ds_Minute; LONG ds_Tick; };
struct FileInfoBlock { LONG fib_DirEntryType; char fib_FileName[108]; };
struct DiskObject { char **do_ToolTypes; };
struct IntuiText { int pad; };
struct FileRequester { char *fr_Drawer; char *fr_File; };
struct Window { int pad; };
struct Screen { int pad; };
struct Process { int pad; };
struct WBArg { char *wa_Name; };
struct WBStartup { struct WBArg *sm_ArgList; };
struct Locale { int pad; };

typedef struct { int pad; } Object;

#define MUI_TRUE 1
#define MUIM_NList_GetEntry 1
#define MUIV_NList_GetEntry_Active 0
#define MUIM_NList_InsertSingle 2
#define MUIV_NList_Insert_Bottom 0
#define MUIM_NList_Sort 3
#define MUIM_NList_Clear 4
#define MUIA_NList_Quiet 5
#define MUIM_List_InsertSingle 6
#define MUIV_List_Insert_Bottom 0
#define MUIM_List_GetEntry 7
#define MUIV_List_GetEntry_Active 0
#define MUIA_String_Contents 8
#define MUIA_Text_Contents 9
#define MUIA_Window_Sleep 10
#define MUIA_Window_Open 11
#define MUIA_Window_ActiveObject 12
#define MUIA_Selected 13
#define MUIA_Disabled 14
#define MUIA_ShowMe 15
#define MUIA_Cycle_Active 16
#define MUIA_Radio_Active 17
#define MUIM_TextEditor_ExportText 18
#define MUIA_TextEditor_Contents 19
#define MUIA_Application_Copyright 20
#define MUIA_Application_Description 21
#define MUIA_Window_Title 22
#define MUIA_Menuitem_Title 23
#define MUIA_FrameTitle 24
#define MUIO_Button 1
#define ASL_FileRequest 0
#define ASLFR_TitleText 1
#define ASLFR_PositiveText 2
#define ASLFR_DoSaveMode 3
#define ASLFR_InitialDrawer 4
#define ICONPUTA_DropNewIconToolTypes 5
#define ICONA_ErrorCode 6

#define DoMethod(obj, ...) 0
#define get(obj, attr, store) (*(store) = 0)
#define set(obj, attr, val) ((void)(obj), (void)(attr), (void)(val))
#define nnset set
#define Label(x) 0
#define SimpleButton(x) 0
#define MUI_MakeObject(kind, ...) 0

extern struct Library *IconBase;
extern struct Library *LocaleBase;
extern struct Library *WorkbenchBase;
extern struct Catalog *Catalog;
struct Catalog { int pad; };

void *AllocVec(unsigned long size, unsigned long flags);
void FreeVec(void *p);
BPTR Lock(const char *n, LONG m);
void UnLock(BPTR l);
BPTR CurrentDir(BPTR l);
int Examine(BPTR l, struct FileInfoBlock *f);
int ExNext(BPTR l, struct FileInfoBlock *f);
BPTR Open(const char *n, LONG m);
void Close(BPTR f);
char *FGets(BPTR f, char *b, unsigned long s);
int Execute(const char *c, int a, int b);
struct DiskObject *GetDiskObjectNew(const char *n);
void FreeDiskObject(struct DiskObject *d);
struct DiskObject *GetIconTags(const char *n, ...);
int PutIconTags(const char *n, struct DiskObject *d, ...);
char *FindToolType(char **t, const char *n);
int MatchToolValue(const char *v, const char *n);
char *GetCatalogStr(void *c, long id, char *d);

#endif
