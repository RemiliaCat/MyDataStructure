#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date {
    int year;
    int month;
    int day;
};

struct Student {
    char id[10];
    char name[50];
    struct Date birthday;
};

struct Student *stu[10000];

struct Node {
    struct Student *one;
    struct Node *next;
};

struct Student *searchStudent(char id[10]) {
    for (int i = 0; i < 10000; ++i) {
        if (strcmp(stu[i]->id, id) == 0) {
            return stu[i];
        }
    }
    return NULL;
}

struct Node *createList(struct Node *head, char courseName[40]) {
    char id[10] = "0";
    struct Node *pCur = head;
    while (1) {
        scanf("%9s", id);
        if (strcmp(id, "0") == 0) {
            break;
        }
        struct Student *searched = searchStudent(id);
        if (searched == NULL) {
            break;
        }
        struct Node *pNew = (struct Node *)malloc(sizeof(struct Node));
        pNew->one = searched;
        pNew->next = NULL;
        if (pCur == NULL) {
            head = pNew;
            pCur = pNew;
        } else {
            pCur->next = pNew;
            pCur = pNew;
        }
    }
    return head;
}

// 1: d1 earlier; 0: d2 earlier
int checkEarlier(struct Date d1, struct Date d2) {
    if (d1.year != d2.year) {
        return d1.year < d2.year;
    }
    if (d1.month != d2.month) {
        return d1.month < d2.month;
    }
    return d1.day < d2.day;
}

struct Node *merge(struct Node *h1, struct Node *h2) {
    struct Node *res = NULL;
    struct Node *pCur = NULL;
    for (struct Node *p = h1; p != NULL; p = p->next) {
        for (struct Node *q = h2; q != NULL; q = q->next) {
            if (strcmp(p->one->id, q->one->id) == 0) {
                struct Node *pNew = (struct Node *)malloc(sizeof(struct Node));
                pNew->one = p->one;
                pNew->next = NULL;
                if (res == NULL) {
                    res = pNew;
                    pCur = pNew;
                } else {
                    pCur->next = pNew;
                    pCur = pNew;
                }
                break;
            }
        }
    }
    for (struct Node *p = res; p != NULL; p = p->next) {
        struct Node *mined = p;
        for (struct Node *q = p->next; q != NULL; q = q->next) {
            if (checkEarlier(q->one->birthday, mined->one->birthday)) {
                mined = q;
            }
        }
        if (mined != p) {
            struct Student *tmp = p->one;
            p->one = mined->one;
            mined->one = tmp;
        }
    }
    return res;
}

int main() {
    int index = 0;

    while (1) {
        struct Student *st = (struct Student *)malloc(sizeof(struct Student));
        scanf("%9s", st->id);
        if (strcmp(st->id, "0") == 0) {
            free(st);
            break;
        }
        scanf(
            "%49s %d-%d-%d",
            st->name,
            &st->birthday.year,
            &st->birthday.month,
            &st->birthday.day
        );
        stu[index] = st;
        ++index;
    }
    struct Node *Java = createList(NULL, "Java");
    struct Node *Python = createList(NULL, "Python");
    struct Node *merged = merge(Java, Python);
    printf("\n");
    printf("Id\t\tName\t\tBirthday\t\t\n");
    printf("--------------------------------------------\n");
    for (struct Node *p = merged; p != NULL; p = p->next) {
        printf(
            "%s\t\t%s\t\t%d-%d-%d\n",
            p->one->id,
            p->one->name,
            p->one->birthday.year,
            p->one->birthday.month,
            p->one->birthday.day
        );
    }
    return 0;
}
