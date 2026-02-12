#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_FILES 1000
#define LINE_LEN 1024

typedef struct {
    char path[512];
    long size;
} FileEntry;

FileEntry old_snap[MAX_FILES];
FileEntry new_snap[MAX_FILES];
int old_count = 0;
int new_count = 0;

/* -------- DIRECTORY SCAN -------- */

void scan_directory(const char *path, FILE *fp) {
    DIR *dir;
    struct dirent *entry;
    struct stat st;
    char fullpath[1024];

    dir = opendir(path);
    if (!dir) return;

    while ((entry = readdir(dir)) != NULL) {

        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0 ||
            strcmp(entry->d_name, "snapshot_old.txt") == 0 ||
            strcmp(entry->d_name, "snapshot_new.txt") == 0)
            continue;

        snprintf(fullpath, sizeof(fullpath),
                 "%s/%s", path, entry->d_name);

        if (stat(fullpath, &st) != 0)
            continue;

        if (S_ISREG(st.st_mode)) {
            fprintf(fp, "%s|%ld\n", fullpath, st.st_size);
        }

        if (S_ISDIR(st.st_mode)) {
            scan_directory(fullpath, fp);
        }
    }

    closedir(dir);
}

/* -------- LOAD SNAPSHOT -------- */

int load_snapshot(const char *filename, FileEntry *list) {
    FILE *fp = fopen(filename, "r");
    char line[LINE_LEN];
    int count = 0;

    if (!fp) return 0;

    while (fgets(line, sizeof(line), fp)) {
        char *sep = strchr(line, '|');
        if (!sep) continue;

        *sep = '\0';
        strcpy(list[count].path, line);
        list[count].size = atol(sep + 1);
        count++;
    }

    fclose(fp);
    return count;
}

/* -------- FIND FILE -------- */

int find_file(FileEntry *list, int count, const char *path) {
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].path, path) == 0)
            return i;
    }
    return -1;
}

/* -------- COMPARE -------- */

void compare_snapshots() {
    printf("\n=== CHANGE REPORT ===\n");

    for (int i = 0; i < new_count; i++) {
        int idx = find_file(old_snap, old_count, new_snap[i].path);

        if (idx == -1) {
            printf("[NEW] %s\n", new_snap[i].path);
        } else if (old_snap[idx].size != new_snap[i].size) {
            printf("[MODIFIED] %s\n", new_snap[i].path);
        }
    }

    for (int i = 0; i < old_count; i++) {
        int idx = find_file(new_snap, new_count, old_snap[i].path);
        if (idx == -1) {
            printf("[DELETED] %s\n", old_snap[i].path);
        }
    }
}

/* -------- MAIN -------- */

int main(void) {
    FILE *fp;

    /* Check if old snapshot exists */
    fp = fopen("snapshot_old.txt", "r");

    if (fp == NULL) {
        /* Create initial snapshot */
        fp = fopen("snapshot_old.txt", "w");
        if (!fp) {
            perror("snapshot_old.txt");
            return 1;
        }

        scan_directory(".", fp);
        fclose(fp);

        printf("Initial snapshot created (snapshot_old.txt)\n");
        return 0;
    }

    fclose(fp);

    /* Create new snapshot */
    fp = fopen("snapshot_new.txt", "w");
    if (!fp) {
        perror("snapshot_new.txt");
        return 1;
    }

    scan_directory(".", fp);
    fclose(fp);

    /* Load snapshots */
    old_count = load_snapshot("snapshot_old.txt", old_snap);
    new_count = load_snapshot("snapshot_new.txt", new_snap);

    /* Compare */
    compare_snapshots();

    /* Update snapshot */
    remove("snapshot_old.txt");
    rename("snapshot_new.txt", "snapshot_old.txt");

    return 0;
}
