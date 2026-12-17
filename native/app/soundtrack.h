#ifndef XB_SOUNDTRACK_H
#define XB_SOUNDTRACK_H
/* Custom soundtracks: each folder in <data>/soundtracks is one soundtrack, its
 * songs turned into what the Xbox dashboard's ripper makes (WMA v2) and indexed
 * in <hdd>/Partition1/TDATA/fffe0000/music/ST.DB. Redone only when the folders change. */
void st_import(const char *data_dir, const char *hdd);

/* what the Soundtracks tab shows: the folders in <data>/soundtracks and the ones added from elsewhere
 * (listed in soundtracks/folders.txt, never copied or moved) */
typedef struct {
    char name[128];
    char path[1024];
    int songs;
    int linked;     /* added from elsewhere (else a folder in soundtracks) */
} StEntry;
void st_ensure_dir(const char *data_dir);   /* makes <data>/soundtracks (and a README in it) */
int st_list(const char *data_dir, StEntry *out, int cap);
int st_link_add(const char *data_dir, const char *path);
int st_link_remove(const char *data_dir, const char *path);
int st_have_ffmpeg(const char *data_dir);
#endif
