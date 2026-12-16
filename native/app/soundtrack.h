#ifndef XB_SOUNDTRACK_H
#define XB_SOUNDTRACK_H
/* Custom soundtracks: each folder in <data>/soundtracks is one soundtrack, its
 * songs turned into what the Xbox dashboard's ripper makes (WMA v2) and indexed
 * in <hdd>/Partition1/TDATA/fffe0000/music/ST.DB. Redone only when the folders change. */
void st_import(const char *data_dir, const char *hdd);
#endif
