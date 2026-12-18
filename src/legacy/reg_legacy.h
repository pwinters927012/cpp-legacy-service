/*
 * reg_legacy.h
 * Registration module v2.3 - section table and waitlist
 *
 * Shared by the enroll screen and the nightly batch.
 * DO NOT TOUCH without talking to Dave first.
 *
 * Last change: 03/14/2005 (D.K.) - bumped MAX_SECTIONS for fall
 */
#ifndef REG_LEGACY_H
#define REG_LEGACY_H

#include <string>

#define MAX_SECTIONS 500
#define MAX_WAIT 30
#define ID_LEN 8
#define CODE_LEN 16

/* return codes */
#define REG_OK 0
#define REG_ENROLLED 1
#define REG_WAITLISTED 2
#define REG_PROMOTED 3
#define ERR_NOT_FOUND -1
#define ERR_FULL -2
#define ERR_BAD_ARGS -3
#define ERR_TABLE_FULL -4
#define ERR_DUP -5

/* section table */
extern char g_sectionIds[MAX_SECTIONS][ID_LEN];
extern char g_courseCodes[MAX_SECTIONS][CODE_LEN];
extern int g_capacity[MAX_SECTIONS];
extern int g_enrolled[MAX_SECTIONS];
extern int g_numSections;

/* waitlist queues, one ring per section */
extern char g_waitList[MAX_SECTIONS][MAX_WAIT][ID_LEN];
extern int g_waitHead[MAX_SECTIONS];
extern int g_waitTail[MAX_SECTIONS];
extern int g_waitCount[MAX_SECTIONS];

/* last error code, set by most functions below */
extern int g_lastError;

void ResetTables();
int AddSection(const char *sectionId, const char *courseCode, int capacity,
               int enrolled);
int FindSection(const char *sectionId);
int FindSectionByCourse(const char *courseCode);
int CountSectionsForCourse(const char *courseCode);

int processEnroll(const char *studentId, const char *sectionId);
int processDrop(const char *studentId, const char *sectionId,
                char *promotedId);

int SeatsLeft(const char *sectionId);
int GetEnrolled(const char *sectionId);
int WaitlistLength(const char *sectionId);
int WaitlistAdd(const char *sectionId, const char *studentId);
int WaitlistGet(const char *sectionId, int pos, char *outId);
int WaitlistPosition(const char *sectionId, const char *studentId);

void PrintSectionTable();

/* copies a std::string into a char buffer of size len */
void StrToBuf(const std::string &s, char *buf, int len);

#endif
