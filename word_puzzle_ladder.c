/*============================================================
 *  Word Puzzle Ladder - Complete C Implementation
 *  Data Structures: Graph, Queue, Hash Set (djb2)
 *  Algorithm: Breadth First Search (BFS)
 *============================================================*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LEN   20
#define HASH_SIZE      1009
#define QUEUE_CAP      10000
#define PATH_CAP       200

typedef struct HashNode {
    char              word[MAX_WORD_LEN];
    struct HashNode  *next;
} HashNode;

typedef struct {
    HashNode *buckets[HASH_SIZE];
    int       count;
} HashSet;

unsigned int hash_word(const char *word) {
    unsigned int h = 5381;
    while (*word)
        h = ((h << 5) + h) ^ (unsigned char)(*word++);
    return h % HASH_SIZE;
}

void hashset_init(HashSet *set) {
    memset(set->buckets, 0, sizeof(set->buckets));
    set->count = 0;
}

bool hashset_contains(HashSet *set, const char *word) {
    unsigned int idx = hash_word(word);
    for (HashNode *n = set->buckets[idx]; n; n = n->next)
        if (strcmp(n->word, word) == 0) return true;
    return false;
}

void hashset_insert(HashSet *set, const char *word) {
    if (hashset_contains(set, word)) return;
    unsigned int idx = hash_word(word);
    HashNode *node = (HashNode*)malloc(sizeof(HashNode));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }
    strcpy(node->word, word);
    node->next = set->buckets[idx];
    set->buckets[idx] = node;
    set->count++;
}

void hashset_free(HashSet *set) {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode *n = set->buckets[i];
        while (n) {
            HashNode *t = n;
            n = n->next;
            free(t);
        }
    }
}

typedef struct {
    char word[MAX_WORD_LEN];
    int  path_idx;
} QNode;

typedef struct {
    QNode items[QUEUE_CAP];
    int   head, tail, size;
} Queue;

void queue_init(Queue *q) {
    q->head = q->tail = q->size = 0;
}

bool queue_empty(Queue *q) {
    return q->size == 0;
}

void queue_push(Queue *q, const char *w, int path_idx) {
    if (q->size == QUEUE_CAP) {
        printf("Queue overflow!\n");
        return;
    }
    strcpy(q->items[q->tail].word, w);
    q->items[q->tail].path_idx = path_idx;
    q->tail = (q->tail + 1) % QUEUE_CAP;
    q->size++;
}

QNode queue_pop(Queue *q) {
    QNode n = q->items[q->head];
    q->head = (q->head + 1) % QUEUE_CAP;
    q->size--;
    return n;
}

typedef struct {
    char word[MAX_WORD_LEN];
    int parent;
} PathEntry;

PathEntry path_store[QUEUE_CAP];
int       path_top = 0;

int path_add(const char *word, int parent) {
    strcpy(path_store[path_top].word, word);
    path_store[path_top].parent = parent;
    return path_top++;
}

bool one_letter_diff(const char *a, const char *b) {
    if (strlen(a) != strlen(b)) return false;
    int diff = 0;
    for (int i = 0; a[i]; i++)
        if (a[i] != b[i]) diff++;
    return diff == 1;
}

int bfs_word_ladder(const char *start, const char *target,
                    HashSet *dict, char result[][MAX_WORD_LEN], int *result_len) {
    if (strlen(start) != strlen(target)) {
        printf("Error: words must have same length!\n");
        return -1;
    }

    Queue   bfs_queue;
    HashSet visited;
    queue_init(&bfs_queue);
    hashset_init(&visited);
    path_top = 0;

    int root = path_add(start, -1);
    queue_push(&bfs_queue, start, root);
    hashset_insert(&visited, start);

    while (!queue_empty(&bfs_queue)) {
        QNode cur = queue_pop(&bfs_queue);

        if (strcmp(cur.word, target) == 0) {
            char tmp[PATH_CAP][MAX_WORD_LEN];
            int idx = cur.path_idx;
            int cnt = 0;

            while (idx != -1) {
                strcpy(tmp[cnt++], path_store[idx].word);
                idx = path_store[idx].parent;
            }

            *result_len = cnt;
            for (int i = 0; i < cnt; i++)
                strcpy(result[i], tmp[cnt - 1 - i]);

            hashset_free(&visited);
            return cnt;
        }

        for (int b = 0; b < HASH_SIZE; b++) {
            for (HashNode *node = dict->buckets[b]; node; node = node->next) {
                if (hashset_contains(&visited, node->word)) continue;
                if (!one_letter_diff(cur.word, node->word)) continue;

                hashset_insert(&visited, node->word);
                int new_idx = path_add(node->word, cur.path_idx);
                queue_push(&bfs_queue, node->word, new_idx);
            }
        }
    }

    hashset_free(&visited);
    return 0;
}

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define MAGENTA "\033[35m"
#define RED     "\033[31m"

void print_banner() {
    printf("\n%s%s", CYAN, BOLD);
    printf("========================================\n");
    printf("      WORD PUZZLE LADDER GAME          \n");
    printf("      BFS + GRAPH + QUEUE + HASHSET    \n");
    printf("========================================\n");
    printf("%s", RESET);
}

void print_result(char path[][MAX_WORD_LEN], int len) {
    printf("\n%s%s  Shortest path (%d steps):%s\n", GREEN, BOLD, len - 1, RESET);
    const char *colors[] = {CYAN, GREEN, YELLOW, MAGENTA, RED};
    for (int i = 0; i < len; i++) {
        printf("  %s%s[%s]%s", colors[i % 5], BOLD, path[i], RESET);
        if (i < len - 1) printf(" --> ");
    }
    printf("\n");
}

int main() {
    print_banner();

    HashSet dict;
    hashset_init(&dict);

    const char *words[] = {
        "cold", "cord", "card", "ward", "warm", "worm", "word", "wore", "core", "care",
        "dare", "bare", "bore", "more", "mare", "make", "lake", "lane", "line", "mine",
        "wine", "vine", "fine", "fire", "hire", "here", "hare", "have", "gave", "cave",
        "cove", "code", "mode", "mole", "role", "pole", "pale", "tale", "tile", "time",
        "lime", "life", "wife", "wide", "hide", "side", "site", "bite", "kite", "mite",
        "mate", "late", "fate", "gate", "gale", "male", "sale", "sole", "hole", "home",
        "hope", "cope", "cape", "came", "game", "name", "same", "sane", "bane", "bone",
        "cone", "done", "dote", "note", "nose", "rose", "rope", "robe", NULL
    };

    for (int i = 0; words[i]; i++) hashset_insert(&dict, words[i]);

    struct {
        char s[8], t[8];
    } tests[] = {
        {"cold", "warm"}, {"code", "mode"}, {"make", "male"}, {"fire", "hire"}, {"bone", "rose"}
    };

    int ntests = sizeof(tests) / sizeof(tests[0]);
    char result[PATH_CAP][MAX_WORD_LEN];
    int result_len;

    for (int t = 0; t < ntests; t++) {
        printf("\n%s%sTest %d | %s -> %s%s\n", YELLOW, BOLD, t + 1, tests[t].s, tests[t].t, RESET);
        result_len = 0;
        int steps = bfs_word_ladder(tests[t].s, tests[t].t, &dict, result, &result_len);
        if (steps > 0) print_result(result, result_len);
        else printf("  %sNo path found.%s\n", RED, RESET);
    }

    printf("\n%s%sInteractive Mode%s\n", MAGENTA, BOLD, RESET);
    char start[MAX_WORD_LEN], target[MAX_WORD_LEN];

    printf("Enter start word  : ");
    if (scanf("%19s", start) != 1) {
        hashset_free(&dict);
        return 1;
    }

    printf("Enter target word : ");
    if (scanf("%19s", target) != 1) {
        hashset_free(&dict);
        return 1;
    }

    result_len = 0;
    int steps = bfs_word_ladder(start, target, &dict, result, &result_len);
    if (steps > 0) print_result(result, result_len);
    else printf("  %sNo path found.%s\n", RED, RESET);

    hashset_free(&dict);
    printf("\n%s%sThank you for playing!%s\n\n", CYAN, BOLD, RESET);
    return 0;
}
