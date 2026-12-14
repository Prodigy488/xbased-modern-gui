/* The session journal: logs/journal.txt, one entry for every game that was run (what it was, how long it ran,
 * how fast, how it ended, what went wrong), written from the run's own log. xbased.log is written over by the next
 * launch; the journal is what is left of every run, and the one file to send with a report. */
#pragma once

#include <stdbool.h>
#include <stddef.h>

/* Writes the entry for the run whose log is `log_path`, unless the log has none to write (a dashboard's, a run that
 * never got to a game) or one was already written (the marker line). `at_exit`: the entry is written by the run
 * itself as it ends, and the log is still xbased.log (kept_stem NULL); otherwise by the next start, as it moves the log
 * to logs/ as "<kept_stem>[ [<tag>]].log". `tag` gets how the run ended when it did not end well ("CRASH", "STOPPED", "NO EXIT", "SIGNAL",
 * "BOOT FAILED"), "" otherwise, for the kept log's name. Returns true when the log is a game's. */
bool nc_journal_record(const char *log_path, const char *logs_dir, const char *kept_stem, bool at_exit, char *tag,
                       size_t tagsz);
