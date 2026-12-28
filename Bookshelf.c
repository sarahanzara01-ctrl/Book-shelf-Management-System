#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BOOKS 100

typedef struct {
    char title[100];
    char genre[50];
    int publication_year;
} Book;

Book books[MAX_BOOKS];
int book_count = 0;
int sort_choice = 1; // 1-title, 2-genre, 3-year

pthread_mutex_t inventory_mutex;
sem_t sort_done;

void input_books() {
    printf("\n📚 How many books do you want to enter? ");
    scanf("%d", &book_count);
    getchar(); // consume newline

    for (int i = 0; i < book_count; ++i) {
        printf("\n📖 Enter Book %d Title: ", i + 1);
        fgets(books[i].title, sizeof(books[i].title), stdin);
        books[i].title[strcspn(books[i].title, "\n")] = 0;

        printf("🏷️  Enter Genre: ");
        fgets(books[i].genre, sizeof(books[i].genre), stdin);
        books[i].genre[strcspn(books[i].genre, "\n")] = 0;

        printf("📅 Enter Publication Year: ");
        scanf("%d", &books[i].publication_year);
        getchar(); // consume newline
    }

    printf("\n🔽 Sort by:\n1. Title\n2. Genre\n3. Year\nEnter choice: ");
    scanf("%d", &sort_choice);
    getchar(); // consume newline
}

void* sort_books(void* arg) {
    printf("\n🔃 Sorting books...\n");

    for (int i = 0; i < book_count - 1; ++i) {
        for (int j = 0; j < book_count - i - 1; ++j) {
            int should_swap = 0;

            if (sort_choice == 1 && strcmp(books[j].title, books[j+1].title) > 0)
                should_swap = 1;
            else if (sort_choice == 2 && strcmp(books[j].genre, books[j+1].genre) > 0)
                should_swap = 1;
            else if (sort_choice == 3 && books[j].publication_year > books[j+1].publication_year)
                should_swap = 1;

            if (should_swap) {
                Book temp = books[j];
                books[j] = books[j+1];
                books[j+1] = temp;
            }
        }
    }

    printf("✅ Sorting complete!\n");
    sem_post(&sort_done);
    pthread_exit(NULL);
}

void* update_inventory(void* arg) {
    sem_wait(&sort_done);

    pthread_mutex_lock(&inventory_mutex);
    printf("\n🗂️  Updated Inventory:\n");
    for (int i = 0; i < book_count; ++i) {
        printf("%s (%s) - %d\n", books[i].title, books[i].genre, books[i].publication_year);
    }

    pthread_mutex_unlock(&inventory_mutex);
    printf("📁 Inventory displayed (File saving disabled in online compiler)\n");
    pthread_exit(NULL);
}

void automation_process() {
    printf("\n🤖 [Automation] Scanning books...\n");
    sleep(2);
    printf("✅ [Automation] Scan complete!\n");
}

void save_user_input() {
    pthread_mutex_lock(&inventory_mutex);
    printf("\n💾 User Input Data:\n");
    for (int i = 0; i < book_count; ++i) {
        printf("%s,%s,%d\n", books[i].title, books[i].genre, books[i].publication_year);
    }
    pthread_mutex_unlock(&inventory_mutex);
    printf("✅ User input displayed (File saving disabled in online compiler)\n");
}

void sort_and_update() {
    if (book_count == 0) {
        printf("⚠️  No books entered yet! Please input books first.\n");
        return;
    }

    pthread_t sorter_thread, inventory_thread;

    automation_process();

    pthread_create(&sorter_thread, NULL, sort_books, NULL);
    pthread_create(&inventory_thread, NULL, update_inventory, NULL);

    pthread_join(sorter_thread, NULL);
    pthread_join(inventory_thread, NULL);
}

int main() {
    pthread_mutex_init(&inventory_mutex, NULL);
    sem_init(&sort_done, 0, 0);

    int choice;

    while (1) {
        printf("\n📚📖 BOOKSHELF ORGANIZER 📖📚\n");
        printf("1️⃣  Enter Books\n");
        printf("2️⃣  Sort & Update Inventory\n");
        printf("3️⃣  Save User Input (Manual)\n");
        printf("4️⃣ Exit\n");
        printf("➡️  Choose an option: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        if (choice == 1) {
            input_books();
        } else if (choice == 2) {
            sort_and_update();
        } else if (choice == 3) {
            if (book_count == 0) {
                printf("⚠️  No books to save!\n");
            } else {
                save_user_input();
            }
        } else if (choice == 4) {
            printf("👋 Exiting program. Goodbye!\n");
            break;
        } else {
            printf("❌ Invalid choice. Please try again.\n");
        }
    }

    pthread_mutex_destroy(&inventory_mutex);
    sem_destroy(&sort_done);

    return 0;
}
