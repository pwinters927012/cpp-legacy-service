/*
 * reg_legacy.cpp
 * Registration module v2.3
 *
 * Section seat table and waitlist queue for the registration system.
 * Called from the enroll screen, the drop screen and the nightly batch.
 *
 * DO NOT TOUCH. This runs every night and it works. Ask Dave.
 *
 * History:
 *   v1.0  08/2001  D.K.  first version (seats only)
 *   v2.0  06/2003  D.K.  added waitlist
 *   v2.1  11/2003  R.M.  credit hour check in processEnroll
 *   v2.2  07/2004  D.K.  waitlist is now a ring buffer, faster
 *   v2.3  03/2005  D.K.  MAX_SECTIONS 300 -> 500 for fall
 */

#include "reg_legacy.h"

#include <string.h>

#include <iostream>
#include <string>

using namespace std;

/* ---- globals ---------------------------------------------------- */

char g_sectionIds[MAX_SECTIONS][ID_LEN];
char g_courseCodes[MAX_SECTIONS][CODE_LEN];
int g_capacity[MAX_SECTIONS];
int g_enrolled[MAX_SECTIONS];
int g_numSections = 0;

char g_waitList[MAX_SECTIONS][MAX_WAIT][ID_LEN];
int g_waitHead[MAX_SECTIONS];
int g_waitTail[MAX_SECTIONS];
int g_waitCount[MAX_SECTIONS];

int g_lastError = 0;

/* temp buffer for the drop code */
char g_tmpWait[MAX_WAIT][ID_LEN];

/* ---- setup ------------------------------------------------------ */

/*
 * ResetTables
 * clears everything. call once at startup before AddSection.
 */
void ResetTables()
{
    int i, j;
    for (i = 0; i < MAX_SECTIONS; i++) {
        g_sectionIds[i][0] = '\0';
        g_courseCodes[i][0] = '\0';
        g_capacity[i] = 0;
        g_enrolled[i] = 0;
        g_waitHead[i] = 0;
        g_waitTail[i] = 0;
        g_waitCount[i] = 0;
        for (j = 0; j < MAX_WAIT; j++) {
            g_waitList[i][j][0] = '\0';
        }
    }
    g_numSections = 0;
    g_lastError = 0;
}

/*
 * AddSection
 * puts one section in the table. returns the slot number or < 0.
 * capacity can be 0 for sections that are not open yet.
 */
int AddSection(const char *sectionId, const char *courseCode, int capacity,
               int enrolled)
{
    if (sectionId == NULL || courseCode == NULL) {
        g_lastError = ERR_BAD_ARGS;
        return ERR_BAD_ARGS;
    }
    if (g_numSections >= MAX_SECTIONS) {
        /* not an error, the batch skips the rest */
        cout << "INFO section table full, skipping " << sectionId << endl;
        g_lastError = ERR_TABLE_FULL;
        return ERR_TABLE_FULL;
    }
    if (strlen(sectionId) >= ID_LEN || strlen(courseCode) >= CODE_LEN) {
        cout << "ERR -3" << endl;
        g_lastError = ERR_BAD_ARGS;
        return ERR_BAD_ARGS;
    }

    int slot = g_numSections;
    strcpy(g_sectionIds[slot], sectionId);
    strcpy(g_courseCodes[slot], courseCode);
    g_capacity[slot] = capacity;
    g_enrolled[slot] = enrolled;
    g_waitHead[slot] = 0;
    g_waitTail[slot] = 0;
    g_waitCount[slot] = 0;
    g_numSections++;

    g_lastError = REG_OK;
    return slot;
}

/* ---- lookups ---------------------------------------------------- */

/*
 * FindSection
 * returns the slot for a section id, or -1.
 */
int FindSection(const char *sectionId)
{
    int i;
    if (sectionId == NULL) {
        g_lastError = ERR_BAD_ARGS;
        return ERR_NOT_FOUND;
    }
    for (i = 0; i < g_numSections; i++) {
        if (strcmp(g_sectionIds[i], sectionId) == 0) {
            g_lastError = REG_OK;
            return i;
        }
    }
    g_lastError = ERR_NOT_FOUND;
    return ERR_NOT_FOUND;
}

/*
 * FindSectionByCourse
 * returns the FIRST slot for a course code, or -1.
 * (copied from FindSection, R.M.)
 */
int FindSectionByCourse(const char *courseCode)
{
    int i;
    if (courseCode == NULL) {
        g_lastError = ERR_BAD_ARGS;
        return ERR_NOT_FOUND;
    }
    for (i = 0; i < g_numSections; i++) {
        if (strcmp(g_courseCodes[i], courseCode) == 0) {
            g_lastError = REG_OK;
            return i;
        }
    }
    g_lastError = ERR_NOT_FOUND;
    return -1;
}

/*
 * CountSectionsForCourse
 * how many sections a course has. used by the batch report.
 */
int CountSectionsForCourse(const char *courseCode)
{
    int i;
    int n = 0;
    if (courseCode == NULL) {
        return 0;
    }
    for (i = 0; i < g_numSections; i++) {
        if (strncmp(g_courseCodes[i], courseCode, CODE_LEN) == 0) {
            n++;
        }
    }
    return n;
}

/* ---- waitlist ring ---------------------------------------------- */

/* puts an id on the back of a section's ring. slot must be good. */
static int ringPush(int slot, const char *studentId)
{
    if (g_waitCount[slot] >= MAX_WAIT) {
        return ERR_FULL;
    }
    strcpy(g_waitList[slot][g_waitTail[slot]], studentId);
    g_waitTail[slot] = (g_waitTail[slot] + 1) % MAX_WAIT;
    g_waitCount[slot]++;
    return REG_OK;
}

/* takes the id off the front of a section's ring into out. */
static int ringPop(int slot, char *out)
{
    if (g_waitCount[slot] <= 0) {
        return ERR_NOT_FOUND;
    }
    strcpy(out, g_waitList[slot][g_waitHead[slot]]);
    g_waitList[slot][g_waitHead[slot]][0] = '\0';
    g_waitHead[slot] = (g_waitHead[slot] + 1) % MAX_WAIT;
    g_waitCount[slot]--;
    return REG_OK;
}

/*
 * WaitlistAdd
 * used at startup to load the waitlist from the file.
 */
int WaitlistAdd(const char *sectionId, const char *studentId)
{
    int slot = FindSection(sectionId);
    if (slot < 0) {
        return ERR_NOT_FOUND;
    }
    if (studentId == NULL || strlen(studentId) >= ID_LEN) {
        g_lastError = ERR_BAD_ARGS;
        return ERR_BAD_ARGS;
    }
    if (ringPush(slot, studentId) != REG_OK) {
        cout << "INFO waitlist full for " << sectionId << endl;
        g_lastError = ERR_FULL;
        return ERR_FULL;
    }
    return REG_OK;
}

/*
 * WaitlistLength
 * -1 if the section is not there
 */
int WaitlistLength(const char *sectionId)
{
    int slot = FindSection(sectionId);
    if (slot < 0) {
        return ERR_NOT_FOUND;
    }
    return g_waitCount[slot];
}

/*
 * WaitlistGet
 * copies the id at position pos (0 = first in line) into outId.
 * outId must hold ID_LEN chars.
 */
int WaitlistGet(const char *sectionId, int pos, char *outId)
{
    int slot = FindSection(sectionId);
    if (slot < 0) {
        return ERR_NOT_FOUND;
    }
    if (pos < 0 || pos >= g_waitCount[slot]) {
        g_lastError = ERR_BAD_ARGS;
        return ERR_BAD_ARGS;
    }
    strcpy(outId, g_waitList[slot][(g_waitHead[slot] + pos) % MAX_WAIT]);
    return REG_OK;
}

/*
 * WaitlistPosition
 * 1 = first in line. 0 = not on the list.
 */
int WaitlistPosition(const char *sectionId, const char *studentId)
{
    int slot = FindSection(sectionId);
    int k;
    if (slot < 0 || studentId == NULL) {
        return 0;
    }
    for (k = 0; k < g_waitCount[slot]; k++) {
        if (strcmp(g_waitList[slot][(g_waitHead[slot] + k) % MAX_WAIT],
                   studentId) == 0) {
            return k + 1;
        }
    }
    return 0;
}

/* ---- seats ------------------------------------------------------ */

int SeatsLeft(const char *sectionId)
{
    int slot = FindSection(sectionId);
    if (slot < 0) {
        return ERR_NOT_FOUND;
    }
    if (g_enrolled[slot] >= g_capacity[slot]) {
        return 0;
    }
    return g_capacity[slot] - g_enrolled[slot];
}

int GetEnrolled(const char *sectionId)
{
    int slot = FindSection(sectionId);
    if (slot < 0) {
        return ERR_NOT_FOUND;
    }
    return g_enrolled[slot];
}

/* ---- enroll ----------------------------------------------------- */

/*
 * processEnroll
 * Main enroll routine. Validates the request, checks credit hours,
 * then gives the student a seat or puts them on the waitlist.
 *
 * returns REG_ENROLLED (1), REG_WAITLISTED (2) or an ERR_ code.
 * also sets g_lastError.
 */
int processEnroll(const char *studentId, const char *sectionId)
{
    int slot = -1;
    int i;
    int k;
    int len;
    int onList = 0;
    int result = 0;

    g_lastError = REG_OK;

    /* check the arguments first */
    if (studentId != NULL && sectionId != NULL) {
        len = (int)strlen(studentId);
        if (len > 0 && len < ID_LEN) {
            /* student id must be all digits */
            for (i = 0; i < len; i++) {
                if (studentId[i] < '0' || studentId[i] > '9') {
                    g_lastError = ERR_BAD_ARGS;
                }
            }
            if (g_lastError == REG_OK) {
                len = (int)strlen(sectionId);
                if (len > 0 && len < ID_LEN) {
                    /* section id must be all digits too */
                    for (i = 0; i < len; i++) {
                        if (sectionId[i] < '0' || sectionId[i] > '9') {
                            g_lastError = ERR_BAD_ARGS;
                        }
                    }
                } else {
                    g_lastError = ERR_BAD_ARGS;
                }
            }
        } else {
            g_lastError = ERR_BAD_ARGS;
        }
    } else {
        g_lastError = ERR_BAD_ARGS;
    }

    if (g_lastError != REG_OK) {
        cout << "ERR " << g_lastError << endl;
        return g_lastError;
    }

    /* find the section (same as FindSection but we need i after) */
    for (i = 0; i < g_numSections; i++) {
        if (strcmp(g_sectionIds[i], sectionId) == 0) {
            slot = i;
            break;
        }
    }

    if (slot == -1) {
        g_lastError = ERR_NOT_FOUND;
        cout << "ERR -1" << endl;
        return ERR_NOT_FOUND;
    }

    /* credit hour check (v2.1) */
    /* max 18 hours, see registrar memo */

    /* is the student already waiting for this one? */
    if (g_waitCount[slot] > 0) {
        for (k = 0; k < g_waitCount[slot]; k++) {
            if (strcmp(g_waitList[slot][(g_waitHead[slot] + k) % MAX_WAIT],
                       studentId) == 0) {
                onList = 1;
            }
        }
    }

    if (onList) {
        g_lastError = ERR_DUP;
        cout << "ERR -5" << endl;
        return ERR_DUP;
    }

    /* seats */
    if (g_capacity[slot] > 0) {
        if (g_enrolled[slot] < g_capacity[slot]) {
            g_enrolled[slot]++;
            result = REG_ENROLLED;
            cout << "enroll ok" << endl;
        } else {
            /* full, try the waitlist */
            if (g_waitCount[slot] < MAX_WAIT) {
                if (strlen(studentId) < ID_LEN) {
                    strcpy(g_waitList[slot][g_waitTail[slot]], studentId);
                    g_waitTail[slot] = (g_waitTail[slot] + 1) % MAX_WAIT;
                    g_waitCount[slot]++;
                    result = REG_WAITLISTED;
                    cout << "waitlist ok " << g_waitCount[slot] << endl;
                } else {
                    result = ERR_BAD_ARGS;
                }
            } else {
                result = ERR_FULL;
                cout << "ERR -2" << endl;
            }
        }
    } else {
        /* capacity 0 means the section is not open yet */
        if (g_waitCount[slot] < MAX_WAIT) {
            strcpy(g_waitList[slot][g_waitTail[slot]], studentId);
            g_waitTail[slot] = (g_waitTail[slot] + 1) % MAX_WAIT;
            g_waitCount[slot]++;
            result = REG_WAITLISTED;
            cout << "waitlist ok " << g_waitCount[slot] << endl;
        } else {
            result = ERR_FULL;
            cout << "ERR -2" << endl;
        }
    }

    /* TODO: email the student (R.M. said next release) */

    if (result < 0) {
        g_lastError = result;
    }
    return result;
}

/* ---- drop ------------------------------------------------------- */

/*
 * processDrop
 * Takes the student out of the section. If they were on the waitlist
 * they come off the waitlist. If they had a seat, the seat goes to the
 * first student waiting and their id is copied into promotedId.
 *
 * returns REG_WAITLISTED (2) if they were waiting, REG_ENROLLED (1) if a
 * seat opened up, REG_PROMOTED (3) if someone moved up, or an ERR_ code.
 */
int processDrop(const char *studentId, const char *sectionId,
                char *promotedId)
{
    int slot = -1;
    int i;
    int k;
    int n;
    int found = -1;

    if (studentId == NULL || sectionId == NULL) {
        g_lastError = ERR_BAD_ARGS;
        return ERR_BAD_ARGS;
    }

    /* find the section */
    for (i = 0; i < g_numSections; i++) {
        if (strcmp(g_sectionIds[i], sectionId) == 0) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        cout << "ERR -1" << endl;
        g_lastError = ERR_NOT_FOUND;
        return ERR_NOT_FOUND;
    }

    /* waiting? */
    for (k = 0; k < g_waitCount[slot]; k++) {
        if (strcmp(g_waitList[slot][(g_waitHead[slot] + k) % MAX_WAIT],
                   studentId) == 0) {
            found = k;
            break;
        }
    }

    if (found >= 0) {
        /* copy everyone else out, then back in from the front */
        n = 0;
        for (k = 0; k < g_waitCount[slot]; k++) {
            if (k != found) {
                strcpy(g_tmpWait[n],
                       g_waitList[slot][(g_waitHead[slot] + k) % MAX_WAIT]);
                n++;
            }
        }
        for (k = 0; k < MAX_WAIT; k++) {
            g_waitList[slot][k][0] = '\0';
        }
        for (k = 0; k < n; k++) {
            strcpy(g_waitList[slot][k], g_tmpWait[k]);
        }
        g_waitHead[slot] = 0;
        g_waitTail[slot] = n % MAX_WAIT;
        g_waitCount[slot] = n;
        cout << "drop ok (wait)" << endl;
        g_lastError = REG_OK;
        return REG_WAITLISTED;
    }

    /* had a seat */
    if (g_enrolled[slot] > 0) {
        g_enrolled[slot]--;
    }
    cout << "drop ok" << endl;

    if (g_waitCount[slot] > 0 && g_enrolled[slot] < g_capacity[slot]) {
        ringPop(slot, promotedId);
        g_enrolled[slot]++;
        cout << "promote " << promotedId << endl;
        g_lastError = REG_OK;
        return REG_PROMOTED;
    }

    g_lastError = REG_OK;
    return REG_ENROLLED;
}

/* ---- reports ---------------------------------------------------- */

/*
 * PrintSectionTable
 * dumps the table for the nightly batch log.
 * format must stay the same, the registrar's spreadsheet reads it.
 */
void PrintSectionTable()
{
    int i;
    int full = 0;
    int waiting = 0;
    char line[80];
    char num[16];

    cout << "SECTION  COURSE          CAP  ENR  WAIT" << endl;
    for (i = 0; i < g_numSections; i++) {
        line[0] = '\0';
        strncpy(line, g_sectionIds[i], sizeof(line) - 1);
        line[sizeof(line) - 1] = '\0';
        strcat(line, "  ");
        strcat(line, g_courseCodes[i]);
        cout << line;
        cout << "  ";
        num[0] = '\0';
        if (g_capacity[i] < 100) {
            cout << " ";
        }
        cout << g_capacity[i] << "  ";
        if (g_enrolled[i] < 100) {
            cout << " ";
        }
        cout << g_enrolled[i] << "  ";
        cout << g_waitCount[i] << num << endl;
        if (g_enrolled[i] >= g_capacity[i]) {
            full++;
        }
        waiting = waiting + g_waitCount[i];
    }
    cout << "sections " << g_numSections << " full " << full << " waiting "
         << waiting << endl;
}

/* ---- helpers ---------------------------------------------------- */

/*
 * StrToBuf
 * the new screens use std::string, this module uses char arrays.
 * copies s into buf and always ends it with a 0.
 */
void StrToBuf(const string &s, char *buf, int len)
{
    if (buf == NULL || len <= 0) {
        return;
    }
    strncpy(buf, s.c_str(), len - 1);
    buf[len - 1] = '\0';
}
