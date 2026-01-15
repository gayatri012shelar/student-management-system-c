#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define DATA_FILE "students.csv"
#define HEADER "Timestamp,Standard,Division,Roll,Name,English,Marathi,Maths1,Maths2,Science1,Science2,HistoryPol,Geography,TLScheme,TL_Hindi,TL_German,TL_French,TL_Sanskrit,TL_Total,GrandTotal,Percentage,Active\n"
#define MAX_NAME 100
#define MAX_LINE 1024
#define CAPACITY 30

typedef enum {
    TL_FULL_HINDI,
    TL_HALF_HIN_GER,
    TL_HALF_HIN_FRE,
    TL_FULL_SANSKRIT
} TLScheme;

typedef struct {
    int standard;
    char division;
    int roll;
    char name[MAX_NAME];

    int eng, marathi, m1, m2, s1, s2, histpol, geo;

    TLScheme scheme;
    int tl_hindi;
    int tl_german;
    int tl_french;
    int tl_sanskrit;
    int tl_total;

    int grand_total;
    double percentage;

    int active;
    char timestamp[32];
} Student;

/* ---------- Utility ---------- */
static void trim_newline(char *s) {
    size_t n = strlen(s);
    if (n && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[n - 1] = '\0';
    }
}

static int in_range_int(int x, int lo, int hi) {
    return (x >= lo && x <= hi);
}

static int read_int(const char *prompt, int lo, int hi) {
    int x;
    char buf[64];

    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) {
            continue;
        }
        if (sscanf(buf, "%d", &x) != 1) {
            printf("Invalid input. Try again.\n");
            continue;
        }
        if (!in_range_int(x, lo, hi)) {
            printf("Value must be between %d and %d.\n", lo, hi);
            continue;
        }
        return x;
    }
}

static void read_str(const char *prompt, char *out, size_t outsz) {
    printf("%s", prompt);
    if (fgets(out, (int)outsz, stdin)) {
        trim_newline(out);
    }
    else {
        out[0] = '\0';
    }
}

static void upper_name(char *s) {
    (void)s;
}

static const char *scheme_to_str(TLScheme s) {
    switch (s) {
        case TL_FULL_HINDI:
            return "FULL_HINDI";
        case TL_HALF_HIN_GER:
            return "HALF_HIN_GER";
        case TL_HALF_HIN_FRE:
            return "HALF_HIN_FRE";
        case TL_FULL_SANSKRIT:
            return "FULL_SANSKRIT";
        default:
            return "UNKNOWN";
    }
}

static TLScheme scheme_for_division(char div) {
    if (div >= 'A' && div <= 'D') {
        return TL_FULL_HINDI;
    }
    if (div >= 'E' && div <= 'F') {
        return TL_HALF_HIN_GER;
    }
    if (div >= 'G' && div <= 'H') {
        return TL_HALF_HIN_FRE;
    }
    return TL_FULL_SANSKRIT; // I–J
}

static void now_timestamp(char out[32]) {
    time_t t = time(NULL);
    struct tm *tmv = localtime(&t);
    strftime(out, 32, "%Y-%m-%d %H:%M:%S", tmv);
}

/* ---------- CSV I/O ---------- */
static void ensure_header(void) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) {
        FILE *fw = fopen(DATA_FILE, "w");
        if (fw) {
            fputs(HEADER, fw);
            fclose(fw);
        }
        return;
    }

    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fclose(f);

    if (sz == 0) {
        FILE *fw = fopen(DATA_FILE, "w");
        if (fw) {
            fputs(HEADER, fw);
            fclose(fw);
        }
    }
}

static void student_compute_totals(Student *s) {
    switch (s->scheme) {
        case TL_FULL_HINDI:
            s->tl_total = s->tl_hindi;
            break;
        case TL_HALF_HIN_GER:
            s->tl_total = s->tl_hindi + s->tl_german;
            break;
        case TL_HALF_HIN_FRE:
            s->tl_total = s->tl_hindi + s->tl_french;
            break;
        case TL_FULL_SANSKRIT:
            s->tl_total = s->tl_sanskrit;
            break;
    }

    s->grand_total = s->eng + s->marathi + s->m1 + s->m2 + s->s1 + s->s2
                   + s->histpol + s->geo + s->tl_total;
    s->percentage = (s->grand_total / 600.0) * 100.0;
}

static void write_student_csv(FILE *f, const Student *s) {
    fprintf(
        f,
        "%s,%d,%c,%d,%s,%d,%d,%d,%d,%d,%d,%d,%d,%s,%d,%d,%d,%d,%d,%d,%.2f,%d\n",
        s->timestamp,
        s->standard, s->division, s->roll, s->name,
        s->eng, s->marathi, s->m1, s->m2, s->s1, s->s2, s->histpol, s->geo,
        scheme_to_str(s->scheme),
        s->tl_hindi, s->tl_german, s->tl_french, s->tl_sanskrit, s->tl_total,
        s->grand_total, s->percentage, s->active
    );
}

static int parse_student_csv(const char *line, Student *s) {
    char ts[32], div, name[MAX_NAME], scheme[32];

    char buf[MAX_LINE + 4];
    strncpy(buf, line, MAX_LINE);
    buf[MAX_LINE] = '\0';

    char *tok;
    int col = 0;
    char *saveptr = NULL;

    tok = strtok_r(buf, ",", &saveptr);
    if (!tok) return 0;

    char *cols[22];
    while (tok && col < 22) {
        cols[col++] = tok;
        tok = strtok_r(NULL, ",", &saveptr);
    }
    if (col != 22) return 0;

    strncpy(ts, cols[0], sizeof(ts));
    ts[sizeof(ts) - 1] = '\0';

    s->standard = atoi(cols[1]);
    div = cols[2][0];
    s->division = div;
    s->roll = atoi(cols[3]);

    strncpy(name, cols[4], sizeof(name));
    name[sizeof(name) - 1] = '\0';

    s->eng = atoi(cols[5]);
    s->marathi = atoi(cols[6]);
    s->m1 = atoi(cols[7]);
    s->m2 = atoi(cols[8]);
    s->s1 = atoi(cols[9]);
    s->s2 = atoi(cols[10]);
    s->histpol = atoi(cols[11]);
    s->geo = atoi(cols[12]);

    strncpy(scheme, cols[13], sizeof(scheme));
    scheme[sizeof(scheme) - 1] = '\0';

    if (strcmp(scheme, "FULL_HINDI") == 0) {
        s->scheme = TL_FULL_HINDI;
    }
    else if (strcmp(scheme, "HALF_HIN_GER") == 0) {
        s->scheme = TL_HALF_HIN_GER;
    }
    else if (strcmp(scheme, "HALF_HIN_FRE") == 0) {
        s->scheme = TL_HALF_HIN_FRE;
    }
    else {
        s->scheme = TL_FULL_SANSKRIT;
    }

    s->tl_hindi = atoi(cols[14]);
    s->tl_german = atoi(cols[15]);
    s->tl_french = atoi(cols[16]);
    s->tl_sanskrit = atoi(cols[17]);
    s->tl_total = atoi(cols[18]);
    s->grand_total = atoi(cols[19]);
    s->percentage = atof(cols[20]);
    s->active = atoi(cols[21]);

    strncpy(s->timestamp, ts, sizeof(s->timestamp));
    s->timestamp[31] = '\0';

    strncpy(s->name, name, sizeof(s->name));
    s->name[MAX_NAME - 1] = '\0';

    return 1;
}

/* ---------- Queries over CSV ---------- */
static int count_active_in_class(int standard, char division) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) {
        return 0;
    }

    char line[MAX_LINE];
    if (!fgets(line, sizeof(line), f)) {
        fclose(f);
        return 0;
    }

    int count = 0;
    while (fgets(line, sizeof(line), f)) {
        Student s;
        if (!parse_student_csv(line, &s)) {
            continue;
        }
        if (s.active == 1 && s.standard == standard && s.division == division) {
            count++;
        }
    }
    fclose(f);
    return count;
}

static int roll_in_use_active(int standard, char division, int roll) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) {
        return 0;
    }

    char line[MAX_LINE];
    if (!fgets(line, sizeof(line), f)) {
        fclose(f);
        return 0;
    }

    while (fgets(line, sizeof(line), f)) {
        Student s;
        if (!parse_student_csv(line, &s)) {
            continue;
        }
        if (s.active == 1 && s.standard == standard && s.division == division && s.roll == roll) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

static int any_header_present(void) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) {
        return 0;
    }

    char line[MAX_LINE];
    int ok = 0;

    if (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "Timestamp,Standard,Division", 27) == 0) {
            ok = 1;
        }
    }
    fclose(f);
    return ok;
}

/* ---------- High-level operations ---------- */
static void add_student(void) {
    int std = read_int("Enter Standard (8-10): ", 8, 10);

    char dBuf[16];
    while (1) {
        read_str("Enter Division (A-J): ", dBuf, sizeof(dBuf));
        if (strlen(dBuf) != 1) {
            printf("Enter a single letter A-J.\n");
            continue;
        }
        dBuf[0] = (char)toupper((unsigned char)dBuf[0]);
        if (dBuf[0] < 'A' || dBuf[0] > 'J') {
            printf("Division must be A-J.\n");
            continue;
        }
        break;
    }
    char div = dBuf[0];

    int current = count_active_in_class(std, div);
    printf("Class capacity is %d. Current active count: %d\n", CAPACITY, current);
    if (current >= CAPACITY) {
        printf("Capacity full for Standard %d Division %c. Cannot add more students.\n", std, div);
        return;
    }

    char prompt[64];
    snprintf(prompt, sizeof(prompt), "Enter Roll (1-%d): ", CAPACITY);
    int roll = read_int(prompt, 1, CAPACITY);

    if (roll == CAPACITY + 1) {
        printf("Capacity is %d. %dth roll number is not allowed.\n", CAPACITY, CAPACITY + 1);
        return;
    }
    if (roll_in_use_active(std, div, roll)) {
        printf("A student with Standard %d, Division %c, Roll %d already exists (Active). Not adding (duplicate).\n",
               std, div, roll);
        return;
    }

    Student s = {0};
    s.standard = std;
    s.division = div;
    s.roll = roll;
    s.active = 1;
    s.scheme = scheme_for_division(div);
    now_timestamp(s.timestamp);

    read_str("Enter Student Name: ", s.name, sizeof(s.name));
    upper_name(s.name);

    s.eng = read_int("English (0-100): ", 0, 100);
    s.marathi = read_int("Marathi (0-100): ", 0, 100);
    s.m1 = read_int("Maths 1 (0-50): ", 0, 50);
    s.m2 = read_int("Maths 2 (0-50): ", 0, 50);
    s.s1 = read_int("Science 1 (0-50): ", 0, 50);
    s.s2 = read_int("Science 2 (0-50): ", 0, 50);

    int hist = read_int("History (0-40): ", 0, 40);
    int pol  = read_int("Political Science (0-20): ", 0, 20);
    s.histpol = hist + pol;

    s.geo = read_int("Geography (0-40): ", 0, 40);

    if (s.scheme == TL_FULL_HINDI) {
        s.tl_hindi = read_int("Third Language - Full Hindi (0-100): ", 0, 100);
    }
    else if (s.scheme == TL_HALF_HIN_GER) {
        s.tl_hindi  = read_int("Third Language - Half Hindi (0-50): ", 0, 50);
        s.tl_german = read_int("Third Language - Half German (0-50): ", 0, 50);
    }
    else if (s.scheme == TL_HALF_HIN_FRE) {
        s.tl_hindi  = read_int("Third Language - Half Hindi (0-50): ", 0, 50);
        s.tl_french = read_int("Third Language - Half French (0-50): ", 0, 50);
    }
    else {
        s.tl_sanskrit = read_int("Third Language - Full Sanskrit (0-100): ", 0, 100);
    }

    student_compute_totals(&s);

    ensure_header();
    FILE *f = fopen(DATA_FILE, "a");
    if (!f) {
        printf("ERROR: Could not open %s for appending.\n", DATA_FILE);
        return;
    }
    write_student_csv(f, &s);
    fclose(f);

    printf("Added: %s (Std %d %c, Roll %d). Total=%d/600, %%=%.2f\n",
           s.name, s.standard, s.division, s.roll, s.grand_total, s.percentage);
}

static void list_all(void) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) {
        printf("No data file yet.\n");
        return;
    }

    char line[MAX_LINE];
    if (!fgets(line, sizeof(line), f)) {
        printf("File is empty.\n");
        fclose(f);
        return;
    }

    printf("\n--- All Students (including deleted) ---\n");
    printf("%s", HEADER);

    while (fgets(line, sizeof(line), f)) {
        fputs(line, stdout);
    }

    fclose(f);
}

static void display_class(void) {
    int std = read_int("Enter Standard (8-10): ", 8, 10);

    char dBuf[16];
    while (1) {
        read_str("Enter Division (A-J): ", dBuf, sizeof(dBuf));
        if (strlen(dBuf) != 1) {
            printf("Enter a single letter A-J.\n");
            continue;
        }
        dBuf[0] = (char)toupper((unsigned char)dBuf[0]);
        if (dBuf[0] < 'A' || dBuf[0] > 'J') {
            printf("Division must be A-J.\n");
            continue;
        }
        break;
    }
    char div = dBuf[0];

    FILE *f = fopen(DATA_FILE, "r");
    if (!f) {
        printf("No data file.\n");
        return;
    }

    char line[MAX_LINE];
    if (!fgets(line, sizeof(line), f)) {
        printf("File is empty.\n");
        fclose(f);
        return;
    }

    int shown = 0;
    printf("\nStd %d Div %c — capacity %d\n", std, div, CAPACITY);
    printf("Roll, Name, Eng(100), Mar(100), M1(50), M2(50), Sci1(50), Sci2(50), Hist+Pol(60), Geo(40), TLScheme, TL_Total(100), GrandTotal/600, %% (Active)\n");

    while (fgets(line, sizeof(line), f)) {
        Student s;
        if (!parse_student_csv(line, &s)) {
            continue;
        }
        if (s.standard == std && s.division == div) {
            printf(
                "%3d, %s, %d, %d, %d, %d, %d, %d, %d, %d, %s, %d, %d, %.2f (%s)\n",
                s.roll, s.name, s.eng, s.marathi, s.m1, s.m2, s.s1, s.s2, s.histpol, s.geo,
                scheme_to_str(s.scheme), s.tl_total, s.grand_total, s.percentage,
                s.active ? "Active" : "Deleted"
            );
            shown++;
        }
    }
    fclose(f);

    int current = count_active_in_class(std, div);
    printf("Shown %d rows. Current Active Count: %d / %d\n", shown, current, CAPACITY);
}

static void search_student(void) {
    int std = read_int("Enter Standard (8-10): ", 8, 10);

    char dBuf[16];
    while (1) {
        read_str("Enter Division (A-J): ", dBuf, sizeof(dBuf));
        if (strlen(dBuf) != 1) {
            printf("Enter a single letter A-J.\n");
            continue;
        }
        dBuf[0] = (char)toupper((unsigned char)dBuf[0]);
        if (dBuf[0] < 'A' || dBuf[0] > 'J') {
            printf("Division must be A-J.\n");
            continue;
        }
        break;
    }
    char div = dBuf[0];

    char prompt[64];
    snprintf(prompt, sizeof(prompt), "Enter Roll (1-%d): ", CAPACITY);
    int roll = read_int(prompt, 1, CAPACITY);

    FILE *f = fopen(DATA_FILE, "r");
    if (!f) {
        printf("No data file.\n");
        return;
    }

    char line[MAX_LINE];
    if (!fgets(line, sizeof(line), f)) {
        printf("File is empty.\n");
        fclose(f);
        return;
    }

    int found = 0;
    while (fgets(line, sizeof(line), f)) {
        Student s;
        if (!parse_student_csv(line, &s)) {
            continue;
        }
        if (s.standard == std && s.division == div && s.roll == roll) {
            printf("\nFound: %s (%s)\n", s.name, s.active ? "Active" : "Deleted");
            printf(
                "Std %d %c Roll %d | Total %d /600 | %% %.2f | Scheme %s | Timestamp %s\n",
                s.standard, s.division, s.roll, s.grand_total, s.percentage,
                scheme_to_str(s.scheme), s.timestamp
            );
            found = 1;
        }
    }
    fclose(f);

    if (!found) {
        printf("No record found for Std %d, Div %c, Roll %d.\n", std, div, roll);
    }
}

static void soft_delete(void) {
    int std = read_int("Enter Standard (8-10): ", 8, 10);

    char dBuf[16];
    while (1) {
        read_str("Enter Division (A-J): ", dBuf, sizeof(dBuf));
        if (strlen(dBuf) != 1) {
            printf("Enter a single letter A-J.\n");
            continue;
        }
        dBuf[0] = (char)toupper((unsigned char)dBuf[0]);
        if (dBuf[0] < 'A' || dBuf[0] > 'J') {
            printf("Division must be A-J.\n");
            continue;
        }
        break;
    }
    char div = dBuf[0];

    char prompt[64];
    snprintf(prompt, sizeof(prompt), "Enter Roll (1-%d): ", CAPACITY);
    int roll = read_int(prompt, 1, CAPACITY);

    FILE *fin = fopen(DATA_FILE, "r");
    if (!fin) {
        printf("No data file.\n");
        return;
    }

    char tempFile[] = "students.tmp";
    FILE *fout = fopen(tempFile, "w");
    if (!fout) {
        fclose(fin);
        printf("Cannot open temp file.\n");
        return;
    }

    char line[MAX_LINE];
    if (fgets(line, sizeof(line), fin)) {
        fputs(HEADER, fout);
    }
    else {
        fputs(HEADER, fout);
    }

    int changed = 0;
    while (fgets(line, sizeof(line), fin)) {
        Student s;
        if (!parse_student_csv(line, &s)) {
            fputs(line, fout);
            continue;
        }
        if (s.standard == std && s.division == div && s.roll == roll && s.active == 1) {
            s.active = 0;
            write_student_csv(fout, &s);
            changed = 1;
        } else {
            write_student_csv(fout, &s);
        }
    }

    fclose(fin);
    fclose(fout);

    if (changed) {
        if (remove(DATA_FILE) == 0 && rename(tempFile, DATA_FILE) == 0) {
            printf("Marked Std %d Div %c Roll %d as Deleted. Capacity slot freed.\n", std, div, roll);
        }
        else {
            printf("ERROR: Could not replace original file. Temp is at %s\n", tempFile);
        }
    }
    else {
        remove(tempFile);
        printf("No matching Active record to delete for Std %d Div %c Roll %d.\n", std, div, roll);
    }
}

static void stats(void) {
    printf("\n=== Capacity Stats (Active only) ===\n");
    for (int std = 8; std <= 10; ++std) {
        for (char div = 'A'; div <= 'J'; ++div) {
            int c = count_active_in_class(std, div);
            printf(
                "Std %d Div %c: %d / %d (Scheme: %s)\n",
                std, div, c, CAPACITY, scheme_to_str(scheme_for_division(div))
            );
        }
    }
}

/* ---------- Main Menu ---------- */
static void print_intro(void) {
    printf("=============================================\n");
    printf("--------- Student Management System ---------\n");
    printf(" Standards: 8-10 | Divisions: A-J | Capacity: %d per class\n", CAPACITY);
    printf(" Subjects & Maxima (Grand Total /600):\n");
    printf("  English 100, Marathi 100, Maths1 50, Maths2 50, Science1 50, Science2 50,\n");
    printf("  History 40 + Political Science 20 (stored combined as 60), Geography 40,\n");
    printf("  Third Language depends on division (total 100):\n");
    printf("    A-D: Full Hindi 100 | E-F: Half Hindi 50 + Half German 50\n");
    printf("    G-H: Half Hindi 50 + Half French 50 | I-J: Full Sanskrit 100\n");
    printf(" Results saved in %s (CSV). Header auto-created if missing.\n", DATA_FILE);
    printf(" No duplicates allowed for active (Std+Div+Roll). Deleting frees capacity and roll number.\n");
    printf("=============================================\n\n");
}

int main(void) {
    ensure_header();
    if (!any_header_present()) {
        ensure_header();
    }

    print_intro();

    while (1) {
        printf("\nMenu:\n");
        printf(" 1) Add Student\n");
        printf(" 2) Display All (raw CSV style)\n");
        printf(" 3) Display by Class (Std & Div)\n");
        printf(" 4) Search Student (Std, Div, Roll)\n");
        printf(" 5) Delete Student (soft delete)\n");
        printf(" 6) Capacity Stats\n");
        printf(" 7) Exit\n");

        int choice = read_int("Enter choice (1-7): ", 1, 7);
        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                list_all();
                break;
            case 3:
                display_class();
                break;
            case 4:
                search_student();
                break;
            case 5:
                soft_delete();
                break;
            case 6:
                stats();
                break;
            case 7:
                printf("Bye!\n");
                return 0;
            default:
                break;
        }
    }

    return 0;
}