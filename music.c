/*
 * Music Management System
 * A program to manage a playlist using a doubly linked list.
 * Allows adding songs at the beginning, end, or any position,
 * deleting songs from the beginning, end, or any position,
 * and displaying the playlist in forward or backward order.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structure to represent a song in the playlist
typedef struct song
{
    char artist[100];      // Artist name
    char title[100];       // Song title
    int duration;          // Duration in seconds
    struct song *next;     // Pointer to next song
    struct song *prev;     // Pointer to previous song
} song;

// Function prototypes
song *createSong();
int addSongFirst(song **head, song **tail);
int addSongLast(song **head, song **tail);
int addSongAtAnyPosition(song **head, song **tail, int position);

int deleteSongFirst(song **head, song **tail);
int deleteSongLast(song **head, song **tail);
int deleteSongAtAnyPosition(song **head, song **tail, int position);
int deleteByArtistName(song **head, song **tail);

int DisplayPlaylistForward(song *head);
int DisplayPlaylistBackward(song *tail);

void handleAddMenu(song **head, song **tail);
void handleDeleteMenu(song **head, song **tail);

void freeMemory(song *head);

// Main function: Runs the menu-driven playlist manager.
// Uses a doubly linked list to store songs and allows the user
// to add, delete, or display songs until they choose to exit.
int main(void)
{
    song *head = NULL;
    song *tail = NULL;
    int choice;

    while (true)
    {
        printf("\n====== MUSIC MENU ======\n");
        printf("1. Add Song\n");
        printf("2. Delete Song\n");
        printf("3. Display Forward\n");
        printf("4. Display Backward\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        scanf("%d", &choice);
        getchar(); // flush newline

        switch (choice)
        {
            case 1:
                handleAddMenu(&head, &tail);
                break;

            case 2:
                handleDeleteMenu(&head, &tail);
                break;

            case 3:
                DisplayPlaylistForward(head);
                break;

            case 4:
                DisplayPlaylistBackward(tail);
                break;

            case 5:
                freeMemory(head);
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}

// Function to create a new song by prompting user for details
song *createSong()
{
    song *newSong = malloc(sizeof(*newSong));
    if (newSong == NULL)
        return NULL;

    char artist[100], title[100], buffer[100];
    int duration;

    printf("Enter artist's name: ");
    fgets(artist, sizeof(artist), stdin);
    artist[strcspn(artist, "\n")] = '\0';

    printf("Enter song title: ");
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = '\0';

    printf("Enter duration (sec): ");
    fgets(buffer, sizeof(buffer), stdin);

    char *end;
    duration = strtol(buffer, &end, 10);

    if ((*end != '\n' && *end != '\0') || duration <= 0)
    {
        printf("Invalid number\n");
        free(newSong);
        return NULL;
    }

    strncpy(newSong->artist, artist, sizeof(newSong->artist) - 1);
    newSong->artist[sizeof(newSong->artist) - 1] = '\0';

    strncpy(newSong->title, title, sizeof(newSong->title) - 1);
    newSong->title[sizeof(newSong->title) - 1] = '\0';

    newSong->duration = duration;
    newSong->next = NULL;
    newSong->prev = NULL;

    return newSong;
}

// Function to add a new song at the beginning of the playlist
int addSongFirst(song **head, song **tail)
{
    song *newSong = createSong();
    if (!newSong)
    {
        printf("Failed to add song\n");
        return 1;
    }

    if (*head == NULL)
    {
        *head = *tail = newSong;
    }
    else
    {
        newSong->next = *head;
        (*head)->prev = newSong;
        *head = newSong;
    }

    printf("Song added successfully\n");
    return 0;
}

// Function to add a new song at the end of the playlist
int addSongLast(song **head, song **tail)
{
    song *newSong = createSong();
    if (!newSong)
    {
        printf("Failed to add song\n");
        return 1;
    }

    if (*head == NULL)
    {
        *head = *tail = newSong;
    }
    else
    {
        (*tail)->next = newSong;
        newSong->prev = *tail;
        *tail = newSong;
    }

    printf("Song added successfully\n");
    return 0;
}

int addSongAtAnyPosition(song **head, song **tail, int position)
{
    if (position < 0)
    {
        printf("Invalid position\n");
        return 1;
    }

    song *newSong = createSong();
    if (!newSong)
    {
        printf("Failed to add song\n");
        return 1;
    }

    if (position == 0)
    {
        if (*head == NULL)
        {
            *head = *tail = newSong;
        }
        else
        {
            newSong->next = *head;
            (*head)->prev = newSong;
            *head = newSong;
        }
        printf("Song added successfully\n");
        return 0;
    }

    song *ptr = *head;
    for (int i = 0; i < position - 1 && ptr != NULL; i++)
        ptr = ptr->next;

    if (ptr == NULL)
    {
        printf("Position out of range\n");
        free(newSong);
        return 1;
    }

    if (ptr->next == NULL)
    {
        ptr->next = newSong;
        newSong->prev = ptr;
        *tail = newSong;
    }
    else
    {
        newSong->next = ptr->next;
        ptr->next->prev = newSong;
        ptr->next = newSong;
        newSong->prev = ptr;
    }

    printf("Song added successfully\n");
    return 0;
}

// Function to delete the first song in the playlist
int deleteSongFirst(song **head, song **tail)
{
    if (*head == NULL)
    {
        printf("Playlist is empty\n");
        return 1;
    }
    else if (*head == *tail)
    {
        free(*head);
        *head = *tail = NULL;
        printf("Last song deleted successfully. Playlist is now empty\n");
        return 0;
    }
    song *ptr = *head;
    *head = (*head)->next;
    (*head)->prev = NULL;
    free(ptr);
    printf("Song has been deleted successfully\n");
    return 0;
}

// Function to delete the last song in the playlist
int deleteSongLast(song **head, song **tail)
{
    if (*head == NULL)
    {
        printf("Playlist is empty\n");
        return 1;
    }
    else if (*head == *tail)
    {
        free(*head);
        *head = *tail = NULL;
        printf("Last song deleted successfully. Playlist is now empty\n");
        return 0;
    }
    song *temp = *tail;
    *tail = (*tail)->prev;
    (*tail)->next = NULL;
    free(temp);
    printf("Song has been deleted successfully\n");
    return 0;
}

// Function to delete a song at a specified position in the playlist
int deleteSongAtAnyPosition(song **head, song **tail, int position)
{
    if (position < 0)
    {
        printf("Invalid position\n");
        return 1;
    }
    if (position == 0)
    {
        // Deleting the first song
        if (*head == NULL)
        {
            printf("Playlist is empty\n");
            return 1;
        }
        else if (*head == *tail)
        {
            free(*head);
            *head = *tail = NULL;
            printf("Last song has been deleted. Playlist is now empty\n");
            return 0;
        }
        else
        {
            song *tmp = *head;
            *head = (*head)->next;
            (*head)->prev = NULL;
            free(tmp);
            printf("Song has been deleted successfully\n");
            return 0;
        }
    }
    song *ptr = *head;
    for (int i = 0; i < position - 1 && ptr != NULL; i++)
    {
        ptr = ptr->next;
    }
    if (ptr == NULL)
    {
        printf("Position out of range\n");
        return 1;
    }
    else
    {
        if (ptr->next == NULL)
        {
            printf("Position out of range\n");
            return 1;
        }
        else if (ptr->next == *tail)
        {
            // Deleting the last song
            song *temp = ptr->next;
            ptr->next = NULL;
            *tail = ptr;
            free(temp);
        }
        else
        {
            // Deleting in the middle
            song *temp = ptr->next;
            ptr->next = temp->next;
            temp->next->prev = ptr;
            free(temp);
        }
    }
    printf("Song has been deleted successfully\n");
    return 0;
}

// Function to delete the first song found by artist name
int deleteByArtistName(song **head, song **tail)
{
    char artistName[100];
    printf("Enter artist's name: ");
    fgets(artistName, sizeof(artistName), stdin);
    artistName[strcspn(artistName, "\n")] = '\0';
    if (artistName[0] == '\0')
    {
        printf("Artist name cannot be empty\n");
        return 1;
    }

    song *ptr = *head;
    while (ptr != NULL)
    {
        if (strcmp(ptr->artist, artistName) == 0)
        {
            if (*head == *tail)
            {
                // Only one song in the list
                free(ptr);
                *head = *tail = NULL;
                printf("Song has been deleted successfully. Playlist is now empty\n");
                return 0;
            }
            else if (ptr == *head)
            {
                // Remove the first song
                song *temp = *head;
                *head = (*head)->next;
                (*head)->prev = NULL;
                free(temp);
                printf("Song has been deleted successfully\n");
                return 0;
            }
            else if (ptr == *tail)
            {
                // Remove the last song
                song *temp = *tail;
                *tail = (*tail)->prev;
                (*tail)->next = NULL;
                free(temp);
                printf("Song has been deleted successfully\n");
                return 0;
            }
            else
            {
                // Remove a song from the middle of the playlist
                ptr->prev->next = ptr->next;
                ptr->next->prev = ptr->prev;
                free(ptr);
                printf("Song has been deleted successfully\n");
                return 0;
            }
        }
        ptr = ptr->next;
    }

    printf("Artist not found in playlist\n");
    return 1;
}

// Function to display the playlist from head to tail
int DisplayPlaylistForward(song *head)
{
    if (head == NULL)
    {
        printf("Playlist is empty\n");
        return 1;
    }
    song *ptr = head;
    while (ptr != NULL)
    {
        printf("--------------------------------------------\n");
        printf("%s   : %s\n", "ARTIST", ptr->artist);
        printf("%s    : %s\n", "TITLE", ptr->title);
        printf("%s (sec) : %d\n", "DURATION", ptr->duration);
        printf("--------------------------------------------\n");
        ptr = ptr->next;
    }
    return 0;
}

// Function to display the playlist from tail to head
int DisplayPlaylistBackward(song *tail)
{
    if (tail == NULL)
    {
        printf("Playlist is empty\n");
        return 1;
    }
    song *ptr = tail;
    while (ptr != NULL)
    {
        printf("%s   : %s\n", "ARTIST", ptr->artist);
        printf("%s    : %s\n", "TITLE", ptr->title);
        printf("%s (sec) : %d\n", "DURATION", ptr->duration);
        printf("--------------------------------------------\n");
        ptr = ptr->prev;
    }
    return 0;
}

// Function to display the add-song submenu and execute add actions
void handleAddMenu(song **head, song **tail)
{
    int choice;
    int position;

    while (1)
    {
        printf("\n--- ADD MENU ---\n");
        printf("1. Add at Beginning\n");
        printf("2. Add at End\n");
        printf("3. Add at Position\n");
        printf("4. Back\n");
        printf("Choice: ");

        scanf("%d", &choice);
        getchar(); // flush newline

        switch (choice)
        {
            case 1:
                addSongFirst(head, tail);
                break;

            case 2:
                addSongLast(head, tail);
                break;

            case 3:
                printf("Enter position: ");
                scanf("%d", &position);
                getchar();
                addSongAtAnyPosition(head, tail, position);
                break;

            case 4:
                return;

            default:
                printf("Invalid choice\n");
        }
    }
}

// Function to display the delete-song submenu and execute delete actions
void handleDeleteMenu(song **head, song **tail)
{
    int choice;
    int position;

    while (1)
    {
        printf("\n--- DELETE MENU ---\n");
        printf("1. Delete First Song\n");
        printf("2. Delete Last Song\n");
        printf("3. Delete at Position\n");
        printf("4. Delete by Artist Name\n");
        printf("5. Back\n");
        printf("Choice: ");

        scanf("%d", &choice);
        getchar();

        switch (choice)
        {
            case 1:
                deleteSongFirst(head, tail);
                break;

            case 2:
                deleteSongLast(head, tail);
                break;

            case 3:
                printf("Enter position: ");
                scanf("%d", &position);
                getchar();
                deleteSongAtAnyPosition(head, tail, position);
                break;

            case 4:
                deleteByArtistName(head, tail);
                break;

            case 5:
                return;

            default:
                printf("Invalid choice\n");
        }
    }
}

// Function to free all memory allocated for the playlist
void freeMemory(song *head)
{
    while (head)
    {
        song *tmp = head;
        head = head->next;
        free(tmp);
    }
}