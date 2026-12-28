struct stat;
struct pstat;

//getptable
struct pstat {
  int pid;        // Process ID
  int ppid;       // Parent Process ID
  int state;      // Process state
  char name[16];  // Process name
  uint64 sz;      // Memory size
};
struct rtcdate {
  int second;
  int minute;
  int hour;
  int day;
  int month;
  int year;
};

int gettime(struct rtcdate *rtc);
// system calls
int fork(void);
int exit(int) __attribute__((noreturn));
int wait(int*);
int pipe(int*);
int write(int, const void*, int);
int read(int, void*, int);
int close(int);
int kill(int);
int exec(const char*, char**);
int open(const char*, int);
int mknod(const char*, short, short);
int unlink(const char*);
int fstat(int fd, struct stat*);
int link(const char*, const char*);
int mkdir(const char*);
int chdir(const char*);
int dup(int);
int getpid(void);
char* sbrk(int);
int sleep(int);
int uptime(void);
int kbdint(void);
int countsyscall(void);
int getppid(void);
int rand(void);
int shutdown(void);
// CPU scheduler system calls
int setfcfs(void);
int setpriority(void);
int setrr(void);
int getscheduler(void);
int getmetrics(void);

// ulib.c
int stat(const char*, struct stat*);
char* strcpy(char*, const char*);
void *memmove(void*, const void*, int);
char* strchr(const char*, char c);
int strcmp(const char*, const char*);
void fprintf(int, const char*, ...) __attribute__ ((format (printf, 2, 3)));
void printf(const char*, ...) __attribute__ ((format (printf, 1, 2)));
char* gets(char*, int max);
uint strlen(const char*);
void* memset(void*, int, uint);
int atoi(const char*);
int memcmp(const void *, const void *, uint);
void *memcpy(void *, const void *, uint);
int getptable(int nproc, struct pstat *buffer);
// Wrapper to avoid conflict with grind.c's rand() function
static inline int xv6_rand(void) {
    return rand();
}
// umalloc.c
void* malloc(uint);
void free(void*);
