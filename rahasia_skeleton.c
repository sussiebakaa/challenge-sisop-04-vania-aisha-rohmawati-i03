#define FUSE_USE_VERSION 28
#include <fuse.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <stdlib.h>

// sesuaikan user kalian dan jangan lupa buat direktorinya dulu
static const char *dirpath = "/home/ubuntuDocuments/source_folder"; 

static int xmp_getattr(const char *path, struct stat *stbuf);
static int xmp_readdir(const char *path, void *buf, fuse_fill_dir_t filler, off_t offset, struct fuse_file_info *fi);
static int xmp_mkdir(const char *path, mode_t mode);
static int xmp_unlink(const char *path);
static int xmp_rmdir(const char *path);
static int xmp_read(const char *path, char *buf, size_t size, off_t offset, struct fuse_file_info *fi);
static int xmp_write(const char *path, const char *buf, size_t size, off_t offset, struct fuse_file_info *fi);

// ==========================================================
// UTILITY FUNCTIONS 
// ==========================================================
void enkripsi_caesar(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') str[i] = ((str[i] - 'a' + 3) % 26) + 'a';
        else if (str[i] >= 'A' && str[i] <= 'Z') str[i] = ((str[i] - 'A' + 3) % 26) + 'A';
    }
}

void dekripsi_caesar(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') str[i] = ((str[i] - 'a' - 3 + 26) % 26) + 'a';
        else if (str[i] >= 'A' && str[i] <= 'Z') str[i] = ((str[i] - 'A' - 3 + 26) % 26) + 'A';
    }
}

void tulis_audit_log(const char *operasi, const char *path) {
    FILE *log_file = fopen("/var/log/sisop26_fuse.log", "a");
    if (log_file == NULL) return;
    time_t t = time(NULL);
    struct tm tm_skrg = *localtime(&t);
    fprintf(log_file, "[%02d/%02d/%d %02d:%02d:%02d] - [%s] - [%s]\n",
            tm_skrg.tm_mday, tm_skrg.tm_mon + 1, tm_skrg.tm_year + 1900,
            tm_skrg.tm_hour, tm_skrg.tm_min, tm_skrg.tm_sec, operasi, path);
    fclose(log_file);
}

// ==========================================================
// OPERASI FUSE (AREA KERJA PRAKTIKAN)
// ==========================================================

static int xmp_getattr(const char *path, struct stat *stbuf)
{
    int res;
    char fpath[1000];
    char nama_file[500];
    strcpy(nama_file, path);

    // TODO SOAL 1B: (Bagian Dekripsi Sistem)
    // Jika nama_file (dimulai dari index 1) berawalan "vhfuhw_", panggil fungsi dekripsi_caesar(nama_file + 1).
    
    // [TULIS KODE KALIAN DI SINI]
    if (strncmp(nama_file +1, "vhfuhw_", 7) == 0){
    dekripsi_caesar(nama_file +1);
    }


    // TODO SOAL 2: (Pengalihan Jalur Karantina)
    // Susun jalur asli ke dalam variabel 'fpath' menggunakan sprintf:
    // - Jika nama_file mengandung kata "danger", arahkan ke subfolder karantina: "%s/karantina%s", dirpath, nama_file
    // - Jika tidak, arahkan ke jalur normal: "%s%s", dirpath, nama_file
    
    // [TULIS KODE KALIAN DI SINI]
    


    // --- System Call (Jangan Diubah) ---
    res = lstat(fpath, stbuf);
    if (res == -1) return -errno;
    return 0;
}

static int xmp_readdir(const char *path, void *buf, fuse_fill_dir_t filler,
                       off_t offset, struct fuse_file_info *fi)
{
    char fpath[1000];
    if (strcmp(path, "/") == 0) sprintf(fpath, "%s", dirpath);
    else sprintf(fpath, "%s%s", dirpath, path);

    int res = 0; DIR *dp; struct dirent *de;
    (void)offset; (void)fi;

    dp = opendir(fpath);
    if (dp == NULL) return -errno;

    while ((de = readdir(dp)) != NULL) {
        struct stat st;
        memset(&st, 0, sizeof(st));
        st.st_ino = de->d_ino;
        st.st_mode = de->d_type << 12;

        char nama_file[256];
        strcpy(nama_file, de->d_name);

        // TODO SOAL 1A: (Bagian Enkripsi Tampilan)
        // Jika variabel 'nama_file' berawalan "secret_", panggil fungsi enkripsi_caesar(nama_file)
        // Lakukan ini SEBELUM nama_file dimasukkan ke dalam fungsi filler!
        
        // [TULIS KODE KALIAN DI SINI]
        
        if (strncmp(nama_file, "secret_", 7) == 0) {
        enkripsi_caesar(nama_file);
        }



        // --- Fungsi Filler (Jangan Diubah) ---
        res = (filler(buf, nama_file, &st, 0));
        if (res != 0) break;
    }
    closedir(dp);
    return 0;
}

static int xmp_unlink(const char *path)
{
    char fpath[1000]; char nama_file[500]; strcpy(nama_file, path);
    if (strncmp(nama_file + 1, "vhfuhw_", 7) == 0) dekripsi_caesar(nama_file + 1);
    sprintf(fpath, "%s%s", dirpath, nama_file);

    int res = unlink(fpath);
    if (res == -1) return -errno;

    // TODO SOAL 3A: Panggil fungsi audit log untuk operasi penghapusan file di sini!

    // [TULIS KODE KALIAN DI SINI]


    return 0;
}

static int xmp_rmdir(const char *path)
{
    char fpath[1000]; sprintf(fpath, "%s%s", dirpath, path);
    int res = rmdir(fpath);
    if (res == -1) return -errno;
    
    // TODO SOAL 3B: Panggil fungsi audit log untuk operasi penghapusan folder di sini!
    
    // [TULIS KODE KALIAN DI SINI]


    return 0;
}

static int xmp_mkdir(const char *path, mode_t mode) {
    char fpath[1000];
    if (strstr(path, "danger") != NULL) {
        char folder_karantina[1000]; sprintf(folder_karantina, "%s/karantina", dirpath);
        mkdir(folder_karantina, 0755);
        sprintf(fpath, "%s/karantina%s", dirpath, path);
    } else {
        sprintf(fpath, "%s%s", dirpath, path);
    }
    int res = mkdir(fpath, mode);
    if (res == -1) 
        return -errno; 
        
    return 0;
}

static int xmp_read(const char *path, char *buf, size_t size, off_t offset, struct fuse_file_info *fi) {
    char fpath[1000]; char nama_file[500]; strcpy(nama_file, path);
    if (strncmp(nama_file + 1, "vhfuhw_", 7) == 0) dekripsi_caesar(nama_file + 1);
    sprintf(fpath, "%s%s", dirpath, nama_file);
    int fd = open(fpath, O_RDONLY); if (fd == -1) return -errno;
    int res = pread(fd, buf, size, offset); if (res == -1) res = -errno;
    close(fd); return res;
}

static int xmp_write(const char *path, const char *buf, size_t size, off_t offset, struct fuse_file_info *fi) {
    char fpath[1000]; char nama_file[500]; strcpy(nama_file, path);
    if (strncmp(nama_file + 1, "vhfuhw_", 7) == 0) dekripsi_caesar(nama_file + 1);
    sprintf(fpath, "%s%s", dirpath, nama_file);
    int fd = open(fpath, O_WRONLY); if (fd == -1) return -errno;
    int res = pwrite(fd, buf, size, offset); if (res == -1) res = -errno;
    close(fd); return res;
}

static struct fuse_operations xmp_oper = {
    .getattr = xmp_getattr, .readdir = xmp_readdir, .read = xmp_read,
    .mkdir = xmp_mkdir, .unlink = xmp_unlink, .rmdir = xmp_rmdir, .write = xmp_write,
};

int main(int argc, char *argv[]) {
    umask(0); return fuse_main(argc, argv, &xmp_oper, NULL);
}

// yayyy selamat menamatkan modul 4 ꉂ(˵˃ ᗜ ˂˵)ꉂ(˵˃ ᗜ ˂˵)ꉂ(˵˃ ᗜ ˂˵), kalian hebattt!!
