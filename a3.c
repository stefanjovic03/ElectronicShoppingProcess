//---------------------------------------------------------------------------------------------------------------------
// <Dieses Programm verwaltet eine elektronische Einkaufsliste, mit der Benutzer Artikel und Mengen hinzufügen, sortieren und die
// Liste ausdrucken können>
//
//
// Tutor: <Killian Kier (skip if you are not assigned yet)>
//
// Author: <12233317>
//---------------------------------------------------------------------------------------------------------------------
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ERROR 1
#define CORRECT 0

//---------------------------------------------------------------------------------------------------------------------
/// Liest eine Benutzereingabe mit dynamischer Speicherzuweisung.
/// @param prompt Eine Nachricht, die vor dem Lesen der Eingabe angezeigt werden soll.
/// @return Zeiger auf den dynamisch zugewiesenen String oder NULL im Fehlerfall.
char* input_string(const char* prompt) 
{
  printf("%s", prompt); // Eigentliche Nachricht, die dem Benutzer vor der Eingabe angezeigt wird.
  size_t buffer_size = 10; // Speicher mit der Größe (10 Byte), für die Speicherung von Benutzereingaben.
  size_t length = 0;
  char* buffer = malloc(buffer_size);

  if (!buffer) 
  {
    printf("[ERROR] Memory allocation failed!\n\n");
    return NULL;
  }

  int c;
  while ((c = getchar()) != '\n' && c != EOF) // Wir verwenden die Funktion getchar(), um ein einzelnes Zeichen aus dem Eingabestream zu lesen.
  {
    if (length + 1 >= buffer_size) 
    {
      buffer_size *= 2;
      char* new_buffer = realloc(buffer, buffer_size);

      if (!new_buffer) 
      {
        free(buffer);
        printf("[ERROR] Memory allocation failed!\n\n");
        return NULL;
      }
      buffer = new_buffer;
    }
    buffer[length++] = c;
  }

  buffer[length] = '\0';

  if (length == 0) 
  {
    free(buffer);
    return NULL;
  }

  return buffer;
}

//---------------------------------------------------------------------------------------------------------------------
/// Liest und validiert eine Ganzzahleingabe des Benutzers und stellt sicher, dass es sich um eine positive Zahl handelt.
/// @param prompt Eine Nachricht, die vor dem Lesen der Eingabe angezeigt werden soll.
/// @return Der ganzzahlige Wert oder -1, wenn der Benutzer „quit“ eingibt.
int input_quantity(const char* prompt) 
{
  while (1) 
  {
    char* input = input_string(prompt);
    
    if (!input) 
    {
      printf("[ERROR] The quantity must be an integer!\n\n");
      continue;
    }

    if (strcmp(input, "quit") == 0) 
    {
      free(input);
      return -1;
    }
    
    char* end;
    long value = strtol(input, &end, 10); // Die Funktion strtol() versucht, den Anfangsteil des Strings in eine Zahl umzuwandeln.

    if (*end != '\0' || end == input || input[0] == ' ') // Die Bedingung prüft, ob die Eingabe aufgrund von zusätzlichen Zeichen, leeren Eingaben oder führenden Leerzeichen keine gültige Zahl ist.
    {
      printf("[ERROR] The quantity must be an integer!\n\n");
      free(input);
      continue;
    }

    if (value <= 0)
    {
      printf("[ERROR] The quantity must be greater than 0!\n\n");
      free(input);
      continue;
    }

    free(input);
    return (int)value;
  }
}

//---------------------------------------------------------------------------------------------------------------------
/// Diese Funktion sortiert die Artikel in der Einkaufsliste alphabetisch und bei identischen Artikeln nach Menge.
/// @param items Array von Elementnamen.
/// @param quantities Array von Artikelmengen.
/// @param count Anzahl der Elemente in der Liste.
void sort_items(char** items, int* quantities, int count)
{
  for (int i = 0; i < count - 1; i++) // Hier sortieren wir die Liste so, dass die kleinsten Elemente (bzw. diejenigen, die alphabetisch an erster Stelle stehen) am Anfang stehen.
  {
    for (int j = i + 1; j < count; j++) // Hier prüfen wir, ob das aktuelle Element vor dem nächsten kommen sollte.
    {
      if (strcmp(items[i], items[j]) > 0 || (strcmp(items[i], items[j]) == 0 && quantities[i] > quantities[j])) 

      // Hier prüfen wir, ob items[i] alphabetisch größer als items[j] ist.
      // Wenn zwei Elemente alphabetisch gleich sind, vergleichen wir ihre Mengen.

      {
        char* temp_item = items[i];
        items[i] = items[j]; // Hier ersetzen wir Elementnamen
        items[j] = temp_item; // Hier verwenden wir eine temporäre Variable (temp_item), um Zeiger auf Strings zu ersetzen.

        int temp_quantity = quantities[i];
        quantities[i] = quantities[j]; // Hier ersetzen wir die Mengen
        quantities[j] = temp_quantity; // Hier verwenden wir eine temporäre Variable (temp_quantity)
      }
    }
  }
}

// Am Ende dieser Funktion wird die Liste der Elemente alphabetisch nach Namen und nach gleichnamiger Menge sortiert.

//---------------------------------------------------------------------------------------------------------------------
/// Druckt die Einkaufsliste mit Artikelnamen und den jeweiligen Mengen.
/// @param shopping_list_name Der Name der Einkaufsliste.
/// @param items Array von Elementnamen.
/// @param quantities Array von Artikelmengen.
/// @param count Anzahl der Elemente in der Liste.
void print_list(const char* shopping_list_name, char** items, int* quantities, int count)
{
  printf("\nShopping list: %s\n", shopping_list_name); // Diese Funktion gibt zuerst den Namen der Liste aus.
  for (int i = 0; i < count; i++)
  {
    printf(" * %d %s\n", quantities[i], items[i]); // Dann durchläuft diese Funktion die Artikel und Menegenarrays und gibt jeden Artikel und jede Menge im folgenden Format aus.
  }
}

//---------------------------------------------------------------------------------------------------------------------
/// Gibt dynamisch zugewiesenen Speicher für Einkaufslistennamen, Artikel und Mengen frei. 
/// @param shopping_list_name Der Name der Einkaufsliste..
/// @param items Array von Elementnamen.
/// @param count Anzahl der Elemente in der Liste.
void free_memory(char* shopping_list_name, char** items, int count)
{

  if (shopping_list_name) // Wenn ein Einkaufslistenname existiert ist, gibt die Funktion den für disesen Namen dynamischen zugewiesenen Speicher mit 'free' frei. 
  {
    free(shopping_list_name);
  }

  if (items)
  {
    for (int i = 0; i < count; i++)
    {
      free(items[i]);
    }
    free(items);
  }
}

//---------------------------------------------------------------------------------------------------------------------
/// Fordert den Benutzer auf, einen Namen für die Einkaufsliste einzugeben.
/// @return Zeiger auf die dynamisch zugewiesene Zeichenfolge, die die Einkaufsliste enthält, oder NULL, wenn die Eingabe ungültig ist.
char* get_shopping_list_name(void)
{
  while (1)
  {
    char* shopping_list_name = input_string("What do you want to name your shopping list?\n > ");

    if (!shopping_list_name || strcmp(shopping_list_name, "") == 0) // Hier prüfen wir, ob der Name nicht leer ist.
    {
      printf("[ERROR] The name cannot be empty!\n\n");
      free(shopping_list_name);
      continue;
    }

    if (strcmp(shopping_list_name, "quit") == 0) // Hier prüfen wir, ob die Eingabe nicht 'quit' ist.
    {
      free(shopping_list_name);
      return NULL;
    }
    return shopping_list_name;
  } 
}

//---------------------------------------------------------------------------------------------------------------------
/// Verwaltet das Hinzufügen von Artikeln zur Einkaufsliste und ermöglicht dem Benutzer die Eingabe von Namen und Mengen.
/// @param items Zeiger auf das Array der Elementnamen.
/// @param quantities Zeiger auf das Array der Artikelmengen.
/// @return Die Anzahl der zur Liste hinzugefügten Elemente, CORRECT, wenn der Benutzer beendet, oder ERROR, wenn ein Fehler auftritt.
int manage_items(char*** items, int** quantities)
{
  char** local_items = NULL;
  int* local_quantities = NULL;
  int count = 0;
  int string_is_empty = 0;
  
  while (1) // Hier ermöglichen wir dem Benutzer die Eingabe des Artikelnamens und der Menge.
  {
    if (string_is_empty == 0)
    {
    printf("\nItem %d:\n", count + 1);
    }
    char* item_name = input_string("What do you want to add?\n > ");

    if (!item_name || strcmp(item_name, "") == 0) // Hier überprüfen wir, ob der Name nicht leer ist.
    {
      string_is_empty = 1;
      printf("[ERROR] Item name cannot be empty!\n\n");
      free(item_name);
      continue;
    }

    if (strcmp(item_name, "quit") == 0) // Hier überprüfen wir, ob die Eingabe nicht 'quit' ist.
    {
      free(item_name);
      free_memory(NULL, local_items, count);
      free(local_quantities);
      return CORRECT;
    }

    if (strcmp(item_name, "done") == 0) // Hier überprüfen wir, ob die Eingabe nicht 'done' ist.
    {
      free(item_name);
      break;
    }

    int quantity = input_quantity("How many pieces/grams/milliliters of this item do you want to get?\n > ");
    
    if (quantity == -1)
    {
      free(item_name);
      free_memory(NULL, local_items, count);
      free(local_quantities);
      return CORRECT;
    }
    
    char** temp_items = realloc(local_items, (count + 1) * sizeof(char*)); // Hier erweitern wir die Listen dynamisch mit Realloc
    int* temp_quantities = realloc(local_quantities, (count + 1) * sizeof(int));

    if (!temp_items || !temp_quantities)
    {
      printf("[ERROR] Memory allocation failed!\n\n");
      free(item_name);
      free_memory(NULL, local_items, count); // Hier geben wir den Speicher frei und geben einen ERROR zurück, wenn die Anwendung fehlschlägt.
      free(local_quantities);

      return ERROR;
    }

    local_items = temp_items;
    local_quantities = temp_quantities;

    local_items[count] = item_name;
    local_quantities[count] = quantity;

    count++;
  }
  
  *items = local_items;
  *quantities = local_quantities;
  return count;
}

//---------------------------------------------------------------------------------------------------------------------
/// Die Hauptfunktion initialisiert den Einkaufslistenprozess und verarbeitet Benutzerinteraktionen.
/// @return CORRECT, wenn das Programm erfolgreich ausgeführt wird, oder ERROR, wenn das der Fall ist.
int main(void)
{
  printf("\nWelcome to the\nElectronic Shopping Process!\n\n");

  char* shopping_list_name = get_shopping_list_name();
  
  if (!shopping_list_name)
  {
    return CORRECT; // Wenn der Benutzer keinen Namen eingibt, gibt die Funktion CORRECT zurück, was bedeutet, dass das Programm beendet wird.
  }

  char** items = NULL; // Zeiger für Artikel und deren Mengen werden als NULL initialisiert
  int* quantities = NULL;

  int item_count = manage_items(&items, &quantities);
  
  if (item_count == ERROR)
  {
    free_memory(shopping_list_name, items, 0);
    free(quantities);
    return ERROR;
  } 

  else if (item_count == CORRECT)
  {
    free_memory(shopping_list_name, items, 0);
    free(quantities);
    return CORRECT;
  }

  sort_items(items, quantities, item_count);
  print_list(shopping_list_name, items, quantities, item_count);

  free_memory(shopping_list_name, items, item_count);
  free(quantities);

  return CORRECT;
}
