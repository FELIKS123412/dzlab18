#ifndef DATABASE_H
#define DATABASE_H
#define MAX_RECORDS 100

typedef struct {
    int num;
    int h_otb, m_otb;
    int h_prib, m_prib;
    char direction[64];
    double distance;
} train_t;

double trip_hours(const train_t *t);
double avg_speed(const train_t *t);
void print_record(const train_t *t);
void print_records(const train_t *trains, int n);
void edit_record(train_t *trains, int n, int index);
train_t *search_record(train_t *trains, int n, int field);
int cmp_num(const void *a, const void *b);
int cmp_dir(const void *a, const void *b);
int cmp_dist(const void *a, const void *b);
int cmp_speed(const void *a, const void *b);
void sort_records(train_t *trains, int n, int field);
int input_file(const char *filename, train_t *trains);
int output_file(const char *filename, const train_t *trains, int n);

#endif
