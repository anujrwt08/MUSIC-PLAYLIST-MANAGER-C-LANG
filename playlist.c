#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char songName[50];
    struct Node* next;
    struct Node* prev;
};

struct Node* head = NULL;
struct Node* currentSong = NULL;

// Function to add a new song
void addSong(char name[]) {
    struct Node* newSong = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newSong->songName, name);
    newSong->next = NULL;
    newSong->prev = NULL;

    if (head == NULL) {
        head = newSong;
        currentSong = head;
        printf("Song '%s' added as the first song.\n", name);
        return;
    }

    struct Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newSong;
    newSong->prev = temp;

    printf("Song '%s' added to playlist.\n", name);
}

// Function to display playlist
void displayPlaylist() {
    if (head == NULL) {
        printf("\nPlaylist is empty.\n");
        return;
    }

    printf("\n--- Playlist ---\n");
    struct Node* temp = head;
    int index = 1;
    while (temp != NULL) {
        printf("%d. %s\n", index, temp->songName);
        temp = temp->next;
        index++;
    }
}

// Function to play next song
void playNext() {
    if (currentSong == NULL) {
        printf("\nNo song to play.\n");
        return;
    }
    if (currentSong->next == NULL) {
        printf("\nYou are already at the last song.\n");
        return;
    }

    currentSong = currentSong->next;
    printf("\nNow Playing: %s\n", currentSong->songName);
}

// Function to play previous song
void playPrev() {
    if (currentSong == NULL) {
        printf("\nNo song to play.\n");
        return;
    }
    if (currentSong->prev == NULL) {
        printf("\nYou are already at the first song.\n");
        return;
    }

    currentSong = currentSong->prev;
    printf("\nNow Playing: %s\n", currentSong->songName);
}

// Function to search song
void searchSong(char name[]) {
    struct Node* temp = head;
    while (temp != NULL) {
        if (strcmp(temp->songName, name) == 0) {
            printf("\nSong '%s' found in playlist.\n", name);
            return;
        }
        temp = temp->next;
    }
    printf("\nSong '%s' not found.\n", name);
}

// Function to delete song
void deleteSong(char name[]) {
    struct Node* temp = head;

    while (temp != NULL && strcmp(temp->songName, name) != 0) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nSong not found.\n");
        return;
    }

    if (temp == head) {
        head = head->next;
        if (head != NULL) head->prev = NULL;
    } else {
        temp->prev->next = temp->next;
        if (temp->next != NULL)
            temp->next->prev = temp->prev;
    }

    printf("\nSong '%s' deleted.\n", name);
    free(temp);
}

int main() {
    int choice;
    char name[50];

    printf("\nMusic Playlist Manager\n");

    while (1) {
        printf("\n-----------------------------\n");
        printf("1. Add Song\n");
        printf("2. Display Playlist\n");
        printf("3. Play Next Song\n");
        printf("4. Play Previous Song\n");
        printf("5. Search Song\n");
        printf("6. Delete Song\n");
        printf("7. Exit\n");
        printf("-----------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear input buffer

        switch (choice) {
            case 1:
                printf("\nEnter song name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                addSong(name);
                break;

            case 2:
                displayPlaylist();
                break;

            case 3:
                playNext();
                break;

            case 4:
                playPrev();
                break;

            case 5:
                printf("\nEnter song to search: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                searchSong(name);
                break;

            case 6:
                printf("\nEnter song to delete: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                deleteSong(name);
                break;

            case 7:
                printf("\nExiting playlist manager... Goodbye!\n");
                exit(0);

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
    return 0;
}
