#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HASH_TABLE_INITIAL_CAPACITY 32
#define MAX_LINE_LENGTH 256

typedef struct {
    char *key;
    int value;
} HashEntry;

typedef struct {
    HashEntry *entries;
    size_t count;
    size_t capacity;
} HashMap;

typedef struct {
    int id;
    char name[32];
    int priority;
    int duration;
    int completed;
    int dependency_count;
    int *dependencies;
} Task;

typedef struct {
    Task *items;
    size_t count;
    size_t capacity;
} TaskArray;

typedef struct {
    int *adjacency;
    size_t *degree;
    size_t count;
    size_t capacity;
} DependencyGraph;

typedef struct {
    TaskArray tasks;
    HashMap lookup;
    DependencyGraph graph;
} Scheduler;

static char *xstrdup(const char *src) {
    size_t len = strlen(src) + 1;
    char *copy = malloc(len);
    if (copy == NULL) {
        fprintf(stderr, "failed to duplicate string\n");
        exit(1);
    }
    memcpy(copy, src, len);
    return copy;
}

static unsigned long hash_string(const char *str) {
    unsigned long hash = 14695981039346656037ull;
    while (*str) {
        hash ^= (unsigned char)(*str++);
        hash *= 1099511628211ull;
    }
    return hash;
}

static void hash_map_init(HashMap *map) {
    map->capacity = HASH_TABLE_INITIAL_CAPACITY;
    map->count = 0;
    map->entries = calloc(map->capacity, sizeof(HashEntry));
    if (map->entries == NULL) {
        fprintf(stderr, "failed to allocate hash map\n");
        exit(1);
    }
}

static void hash_map_destroy(HashMap *map) {
    if (map == NULL || map->entries == NULL) {
        return;
    }
    for (size_t i = 0; i < map->capacity; ++i) {
        free(map->entries[i].key);
    }
    free(map->entries);
    map->entries = NULL;
    map->count = 0;
    map->capacity = 0;
}

static void hash_map_resize(HashMap *map, size_t new_capacity) {
    HashEntry *old_entries = map->entries;
    size_t old_capacity = map->capacity;

    map->entries = calloc(new_capacity, sizeof(HashEntry));
    if (map->entries == NULL) {
        fprintf(stderr, "failed to expand hash map\n");
        exit(1);
    }

    map->capacity = new_capacity;
    map->count = 0;

    for (size_t i = 0; i < old_capacity; ++i) {
        if (old_entries[i].key != NULL) {
            unsigned long slot = hash_string(old_entries[i].key) % map->capacity;
            while (map->entries[slot].key != NULL) {
                slot = (slot + 1) % map->capacity;
            }
            map->entries[slot] = old_entries[i];
            map->count++;
        }
    }

    free(old_entries);
}

static void hash_map_put(HashMap *map, const char *key, int value) {
    if (map == NULL || key == NULL) {
        return;
    }
    if ((double)map->count / (double)map->capacity >= 0.7) {
        hash_map_resize(map, map->capacity * 2);
    }

    unsigned long slot = hash_string(key) % map->capacity;
    while (map->entries[slot].key != NULL) {
        if (strcmp(map->entries[slot].key, key) == 0) {
            map->entries[slot].value = value;
            return;
        }
        slot = (slot + 1) % map->capacity;
    }

    map->entries[slot].key = xstrdup(key);
    map->entries[slot].value = value;
    map->count++;
}

static int hash_map_get(const HashMap *map, const char *key) {
    if (map == NULL || key == NULL || map->entries == NULL) {
        return -1;
    }

    unsigned long slot = hash_string(key) % map->capacity;
    while (map->entries[slot].key != NULL) {
        if (strcmp(map->entries[slot].key, key) == 0) {
            return map->entries[slot].value;
        }
        slot = (slot + 1) % map->capacity;
    }
    return -1;
}

static void task_array_init(TaskArray *array) {
    array->items = NULL;
    array->count = 0;
    array->capacity = 0;
}

static void task_array_push(TaskArray *array, Task task) {
    if (array->count == array->capacity) {
        size_t new_capacity = array->capacity == 0 ? 8 : array->capacity * 2;
        Task *new_items = realloc(array->items, new_capacity * sizeof(Task));
        if (new_items == NULL) {
            fprintf(stderr, "failed to allocate tasks\n");
            exit(1);
        }
        array->items = new_items;
        array->capacity = new_capacity;
    }
    array->items[array->count++] = task;
}

static void task_array_destroy(TaskArray *array) {
    for (size_t i = 0; i < array->count; ++i) {
        free(array->items[i].dependencies);
    }
    free(array->items);
    array->items = NULL;
    array->count = 0;
    array->capacity = 0;
}

static void dependency_graph_init(DependencyGraph *graph, size_t count) {
    graph->count = count;
    graph->capacity = count == 0 ? 1 : count;
    graph->degree = calloc(graph->capacity, sizeof(size_t));
    graph->adjacency = calloc(graph->capacity, sizeof(int));
    if (graph->degree == NULL || graph->adjacency == NULL) {
        fprintf(stderr, "failed to allocate dependency graph\n");
        exit(1);
    }
}

static void dependency_graph_add(DependencyGraph *graph, int from, int to) {
    if (from < 0 || to < 0 || from >= (int)graph->count || to >= (int)graph->count) {
        return;
    }
    size_t idx = (size_t)from;
    size_t degree = graph->degree[idx];
    size_t old_cap = graph->capacity;
    if (degree == old_cap) {
        size_t new_capacity = old_cap == 0 ? 8 : old_cap * 2;
        int *new_adj = realloc(graph->adjacency, new_capacity * sizeof(int));
        if (new_adj == NULL) {
            fprintf(stderr, "failed to expand graph\n");
            exit(1);
        }
        graph->adjacency = new_adj;
        graph->capacity = new_capacity;
    }

    for (size_t i = 0; i < degree; ++i) {
        if (graph->adjacency[idx * graph->capacity + i] == to) {
            return;
        }
    }

    graph->adjacency[idx * graph->capacity + degree] = to;
    graph->degree[idx]++;
}

static void dependency_graph_destroy(DependencyGraph *graph) {
    free(graph->adjacency);
    free(graph->degree);
    graph->adjacency = NULL;
    graph->degree = NULL;
    graph->count = 0;
    graph->capacity = 0;
}

static int task_has_dependency(const Task *task, int dep_id) {
    if (task == NULL || task->dependencies == NULL) {
        return 0;
    }
    for (int i = 0; i < task->dependency_count; ++i) {
        if (task->dependencies[i] == dep_id) {
            return 1;
        }
    }
    return 0;
}

static int task_compare(const void *lhs, const void *rhs) {
    const Task *a = (const Task *)lhs;
    const Task *b = (const Task *)rhs;
    if (a->completed != b->completed) {
        return a->completed - b->completed;
    }
    if (a->priority != b->priority) {
        return b->priority - a->priority;
    }
    if (a->duration != b->duration) {
        return a->duration - b->duration;
    }
    return strcmp(a->name, b->name);
}

static void scheduler_init(Scheduler *scheduler) {
    task_array_init(&scheduler->tasks);
    hash_map_init(&scheduler->lookup);
    dependency_graph_init(&scheduler->graph, 1);
}

static void scheduler_destroy(Scheduler *scheduler) {
    task_array_destroy(&scheduler->tasks);
    hash_map_destroy(&scheduler->lookup);
    dependency_graph_destroy(&scheduler->graph);
}

static int scheduler_find_by_name(const Scheduler *scheduler, const char *name) {
    if (scheduler == NULL || name == NULL) {
        return -1;
    }
    return hash_map_get(&scheduler->lookup, name);
}

static void scheduler_add_task(Scheduler *scheduler, const char *name, int priority, int duration) {
    if (scheduler == NULL || name == NULL || name[0] == '\0') {
        return;
    }

    Task task; 
    memset(&task, 0, sizeof(task));
    task.id = (int)scheduler->tasks.count;
    snprintf(task.name, sizeof(task.name), "%s", name);
    task.priority = priority;
    task.duration = duration;
    task.completed = 0;
    task.dependency_count = 0;
    task.dependencies = NULL;

    if (scheduler->tasks.count == scheduler->graph.count) {
        DependencyGraph *g = &scheduler->graph;
        size_t new_count = g->count + 8;
        int *new_adj = realloc(g->adjacency, new_count * 8 * sizeof(int));
        size_t *new_deg = realloc(g->degree, new_count * sizeof(size_t));
        if (new_adj == NULL || new_deg == NULL) {
            fprintf(stderr, "failed to resize scheduler graph\n");
            exit(1);
        }
        memset(new_adj + g->count * 8, 0, 8 * sizeof(int) * 8);
        memset(new_deg + g->count, 0, 8 * sizeof(size_t));
        g->adjacency = new_adj;
        g->degree = new_deg;
        g->count = new_count;
        g->capacity = new_count * 8;
    }

    task_array_push(&scheduler->tasks, task);
    hash_map_put(&scheduler->lookup, task.name, task.id);
}

static void scheduler_add_dependency(Scheduler *scheduler, const char *task_name, const char *dependency_name) {
    if (scheduler == NULL || task_name == NULL || dependency_name == NULL) {
        return;
    }

    int task_id = scheduler_find_by_name(scheduler, task_name);
    int dep_id = scheduler_find_by_name(scheduler, dependency_name);
    if (task_id < 0 || dep_id < 0 || task_id == dep_id) {
        return;
    }

    Task *task = &scheduler->tasks.items[task_id];
    if (task_has_dependency(task, dep_id)) {
        return;
    }

    int *new_dependencies = realloc(task->dependencies, (task->dependency_count + 1) * sizeof(int));
    if (new_dependencies == NULL) {
        fprintf(stderr, "failed to allocate dependency list\n");
        exit(1);
    }
    task->dependencies = new_dependencies;
    task->dependencies[task->dependency_count++] = dep_id;

    dependency_graph_add(&scheduler->graph, task_id, dep_id);
}

static void scheduler_mark_complete(Scheduler *scheduler, const char *task_name) {
    if (scheduler == NULL || task_name == NULL) {
        return;
    }
    int task_id = scheduler_find_by_name(scheduler, task_name);
    if (task_id >= 0) {
        scheduler->tasks.items[task_id].completed = 1;
    }
}

static void scheduler_print_tasks(const Scheduler *scheduler) {
    if (scheduler == NULL) {
        return;
    }

    puts("=== task overview ===");
    for (size_t i = 0; i < scheduler->tasks.count; ++i) {
        const Task *task = &scheduler->tasks.items[i];
        printf("#%d %-22s priority=%d duration=%d status=%s\n",
               task->id,
               task->name,
               task->priority,
               task->duration,
               task->completed ? "done" : "open");
        if (task->dependency_count > 0) {
            printf("    depends on: ");
            for (int j = 0; j < task->dependency_count; ++j) {
                if (j > 0) {
                    printf(", ");
                }
                printf("%s", scheduler->tasks.items[task->dependencies[j]].name);
            }
            putchar('\n');
        }
    }
    puts("====================");
}

static void scheduler_sort(Scheduler *scheduler) {
    qsort(scheduler->tasks.items, scheduler->tasks.count, sizeof(Task), task_compare);
}

static int is_blank(const char *s) {
    while (*s != '\0') {
        if (!isspace((unsigned char)*s)) {
            return 0;
        }
        s++;
    }
    return 1;
}

static void trim_in_place(char *s) {
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
    size_t start = 0;
    while (s[start] != '\0' && isspace((unsigned char)s[start])) {
        start++;
    }
    if (start > 0) {
        memmove(s, s + start, len - start + 1);
    }
}

static int parse_int_value(const char *text, int *value) {
    char *end = NULL;
    long parsed = strtol(text, &end, 10);
    if (end == text || *end != '\0') {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

static void demo_scheduler(Scheduler *scheduler) {
    scheduler_add_task(scheduler, "bootstrap", 5, 4);
    scheduler_add_task(scheduler, "feature-core", 9, 7);
    scheduler_add_task(scheduler, "feature-UI", 7, 5);
    scheduler_add_task(scheduler, "quality-gate", 8, 6);
    scheduler_add_task(scheduler, "release-pack", 4, 3);
    scheduler_add_task(scheduler, "docs", 2, 4);

    scheduler_add_dependency(scheduler, "feature-core", "bootstrap");
    scheduler_add_dependency(scheduler, "feature-UI", "bootstrap");
    scheduler_add_dependency(scheduler, "quality-gate", "feature-core");
    scheduler_add_dependency(scheduler, "quality-gate", "feature-UI");
    scheduler_add_dependency(scheduler, "release-pack", "quality-gate");
    scheduler_add_dependency(scheduler, "docs", "release-pack");

    scheduler_mark_complete(scheduler, "bootstrap");
    scheduler_mark_complete(scheduler, "feature-core");
    scheduler_mark_complete(scheduler, "feature-UI");
}

static int compute_critical_path_recursive(const Scheduler *scheduler, int task_id, int *memo, int *seen) {
    if (task_id < 0 || task_id >= (int)scheduler->tasks.count) {
        return 0;
    }
    if (seen[task_id]) {
        return memo[task_id];
    }

    seen[task_id] = 1;
    int best = scheduler->tasks.items[task_id].duration;
    for (int i = 0; i < scheduler->tasks.items[task_id].dependency_count; ++i) {
        int dep_id = scheduler->tasks.items[task_id].dependencies[i];
        int dep_value = compute_critical_path_recursive(scheduler, dep_id, memo, seen);
        if (dep_value + scheduler->tasks.items[task_id].duration > best) {
            best = dep_value + scheduler->tasks.items[task_id].duration;
        }
    }
    memo[task_id] = best;
    return best;
}

static void compute_critical_path(const Scheduler *scheduler) {
    int *memo = calloc(scheduler->tasks.count, sizeof(int));
    int *seen = calloc(scheduler->tasks.count, sizeof(int));
    if (memo == NULL || seen == NULL) {
        fprintf(stderr, "failed to allocate critical path state\n");
        exit(1);
    }

    int overall = 0;
    for (size_t i = 0; i < scheduler->tasks.count; ++i) {
        int value = compute_critical_path_recursive(scheduler, (int)i, memo, seen);
        if (value > overall) {
            overall = value;
        }
    }

    printf("critical path estimate: %d units\n", overall);
    free(memo);
    free(seen);
}

static void print_menu(void) {
    puts("Task scheduler demo");
    puts("1. add task");
    puts("2. add dependency");
    puts("3. mark complete");
    puts("4. list tasks");
    puts("5. sort tasks");
    puts("6. show critical path");
    puts("7. exit");
}

static void handle_add_task(Scheduler *scheduler) {
    char name[32];
    char buffer[32];
    int priority = 0;
    int duration = 0;

    printf("task name: ");
    if (!fgets(name, sizeof(name), stdin)) {
        return;
    }
    trim_in_place(name);
    if (name[0] == '\0') {
        puts("name is required.");
        return;
    }

    printf("priority: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) {
        return;
    }
    trim_in_place(buffer);
    if (!parse_int_value(buffer, &priority)) {
        puts("invalid integer priority.");
        return;
    }

    printf("duration: ");
    if (!fgets(buffer, sizeof(buffer), stdin)) {
        return;
    }
    trim_in_place(buffer);
    if (!parse_int_value(buffer, &duration)) {
        puts("invalid integer duration.");
        return;
    }

    scheduler_add_task(scheduler, name, priority, duration);
    printf("added %s\n", name);
}

static void handle_add_dependency(Scheduler *scheduler) {
    char first[32];
    char second[32];

    printf("task name: ");
    if (!fgets(first, sizeof(first), stdin)) {
        return;
    }
    trim_in_place(first);

    printf("depends on: ");
    if (!fgets(second, sizeof(second), stdin)) {
        return;
    }
    trim_in_place(second);

    scheduler_add_dependency(scheduler, first, second);
    printf("dependency added: %s -> %s\n", first, second);
}

static void handle_mark_complete(Scheduler *scheduler) {
    char name[32];
    printf("task name: ");
    if (!fgets(name, sizeof(name), stdin)) {
        return;
    }
    trim_in_place(name);
    scheduler_mark_complete(scheduler, name);
    printf("marked %s complete\n", name);
}

static void run_cli(void) {
    Scheduler scheduler;
    scheduler_init(&scheduler);
    demo_scheduler(&scheduler);

    int running = 1;
    while (running) {
        print_menu();
        printf("choice> ");

        char input[MAX_LINE_LENGTH];
        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }

        trim_in_place(input);
        if (is_blank(input)) {
            continue;
        }

        if (strcmp(input, "1") == 0) {
            handle_add_task(&scheduler);
        } else if (strcmp(input, "2") == 0) {
            handle_add_dependency(&scheduler);
        } else if (strcmp(input, "3") == 0) {
            handle_mark_complete(&scheduler);
        } else if (strcmp(input, "4") == 0) {
            scheduler_print_tasks(&scheduler);
        } else if (strcmp(input, "5") == 0) {
            scheduler_sort(&scheduler);
            scheduler_print_tasks(&scheduler);
        } else if (strcmp(input, "6") == 0) {
            compute_critical_path(&scheduler);
        } else if (strcmp(input, "7") == 0) {
            running = 0;
        } else {
            puts("unknown command");
        }
    }

    scheduler_destroy(&scheduler);
}

int main(void) {
    run_cli();
    return 0;
}
