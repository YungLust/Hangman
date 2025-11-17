#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include "hangman.h"
/*
void print_arr(char arr[], int len){
    for(int i =0; i<len;i++){
        printf("\n%d:%d",i,arr[i]);
    }
}
*/
void print_char_arr(const char arr[]){
    for(int i =0; arr[i]!=0;i++){
        printf("%c",arr[i]);
    }
}

int compare_string(const char arr1[], const char arr2[]){
    int i =0;
    int equal=1;
    while (arr1[i]!=0 || arr2[i]!=0){
        if (arr1[i]!=arr2[i]){
            equal=0;
            break;
        }
        else{
            i++;
        }
    }
    return equal;
}

int get_word(char secret[]){
    // check if file exists first and is readable
    FILE *fp = fopen(WORDLIST_FILENAME, "rb");
    if( fp == NULL ){
        fprintf(stderr, "No such file or directory: %s\n", WORDLIST_FILENAME);
        return 1;
    }

    // get the filesize first
    struct stat st;
    stat(WORDLIST_FILENAME, &st);
    long int size = st.st_size;

    do{
        // generate random number between 0 and filesize
        long int random = (rand() % size) + 1;
        // seek to the random position of file
        fseek(fp, random, SEEK_SET);
        // get next word in row ;)
        int result = fscanf(fp, "%*s %20s", secret);
        if( result != EOF )
            break;
    }while(1);

    fclose(fp);

    return 0;
}

int is_word_guessed(const char secret[], const char letters_guessed[]){
    int guessed =1;
    for (int i =0; secret[i]!=0;i++){
        int found=0;
        for (int j=0; letters_guessed[j]!=0;j++){
            if (secret[i]==letters_guessed[j]){
                found = 1;
                break;
            }
        }
        if (found == 0){
            guessed=0;
            break;
        }
    }
    return guessed;
}

void get_guessed_word(const char secret[], const char letters_guessed[], char guessed_word[]){
    int i=0;
    while(secret[i]!=0){
        guessed_word[i]='_';
        i++;
    }
    guessed_word[i]=0;

    for (int i =0; letters_guessed[i]!=0;i++){
        for (int j =0; secret[j]!=0;j++){
            if (letters_guessed[i]==secret[j]){
                guessed_word[j] = letters_guessed[i];
            }
        }
    }
}

void get_available_letters(const char letters_guessed[], char available_letters[]){
    int offset=0;
    int last_idx=0;
    for (int i =0;i<='z'-'a';i++){
        int ascii_numb = i+'a';
        int found = 0;
        for (int j = 0; letters_guessed[j]!=0; j++){
            if (letters_guessed[j] == ascii_numb){
                found = 1;
                break;
            }
        }
        if(found){
            offset++;
            continue;
        }
        else{
            available_letters[i-offset] = ascii_numb;
        }
        last_idx = i-offset;
    }
    // put 0 to the end of array
    available_letters[last_idx+1]=0;
}

void win(){
    printf("Congratulations, you won!\n");
}

void hangman(const char secret[]){
    int n=0;
    int attempts;
    char letters_guessed[30];
    char guessed_word[30];
    char prev_guessed_word[30];
    char available_letters[30];
    char letters[30];
    char letter;
    letters_guessed[0]=0;
    //count the length of the secret word
    while (secret[n]!=0){
        n++;
    }
    //determine number of attempts
    attempts = n < 6 ? 6 : n ;

    printf("\n+---+---+---+---+---+\n");
    get_guessed_word(secret,"",prev_guessed_word);
    printf("Welcome to the game, Hangman!\n");
    printf("I am thinking of a word that is %d letters long: ",n);
    print_char_arr(prev_guessed_word);
    printf("\n");
    while (attempts && !is_word_guessed(secret,letters_guessed)){
        get_available_letters(letters_guessed,available_letters);
        printf("\n+---+---+---+---+---+\n");
        printf("You have %d guesses left.\n",attempts);
        printf("Available letters: ");
        print_char_arr(available_letters);
        printf("\nPlease guess a letter: ");
        scanf("%s",letters);

        // check if user`s output is only a letter
        if(letters[1]==0){
            letter = letters[0];
            if (letter>='A' && letter<='Z'){ //transfrom captial letters to small
                letter += ('a'-'A');
            }
            else if (letter<'a' || letter>'z'){ //check for valid letter
                printf("Oops! '%c' is not a valid letter.\n",letter);
                continue;
            }
            //check if the letter is used 
            int i = 0;
            int used =0;
            while (letters_guessed[i]>='a' && letters_guessed[i]<='z'){
                if (letter==letters_guessed[i]){
                    printf("Oops! the letter '%c' is used.\n",letter);
                    used=1;
                    break;
                }
                i++;
            }
            // if letter unused add it to array
            if (!used){
                letters_guessed[i]=letter;
                get_guessed_word(secret,letters_guessed,guessed_word);
            }
            else{
                continue;
            }
            //if guessed letter is incorrect then guessed word is the same
            if (compare_string(prev_guessed_word,guessed_word)){
                printf("Oops! The letter '%c' is not in my word: ",letter);
                print_char_arr(guessed_word);
        
                printf("\n");
                attempts--;
            }
            else{
                printf("'%c' was a good guess: ",letter);
                print_char_arr(guessed_word);
                printf("\n");
                //update previous guessed word
                get_guessed_word(secret,letters_guessed,prev_guessed_word); //update previous guessed word
            }
            
        }
        //check if word is exactly 'n' letters
        else if (letters[n]==0 && letters[n-1]!=0){
            if (compare_string(secret,letters)){
                win();
                break;
            }
            else{
                printf("Sorry, bad guess. The word was: ");
                print_char_arr(secret);
                printf("\n");
                break;
            }
        }
        else{
            printf("Please enter the word with %d letters\n",n);
        }

        // check for win condition
        if (compare_string(secret,guessed_word)){
            win();
            break;
        }
    }

    //run out of attempts
    if (!attempts){
        printf("\n+---+---+---+---+---+\n");
        printf("Sorry, you ran out of guesses. The word was ");
        print_char_arr(secret);
        printf(".\n");
    }
}


int main(){
    srand(time(NULL));
    char secret[30];
    char output=0;
    while (1){
        get_word(secret);
        //print_char_arr(secret);
        //printf("\n");
        hangman(secret);
        printf("Play again? [y/n]: ");
        scanf("%c",&output);//buffer scanf
        scanf("%c",&output);
        if (output!='y'){
            break;
        }
    }
    return 0;
    
}
#include <stdio.h>

#include <stdlib.h>

#include <time.h>

#include <sys/stat.h>

#include "hangman.h"

/*
void print_arr(char arr[], int len){
    for(int i =0; i<len;i++){
        printf("\n%d:%d",i,arr[i]);
    }
}
*/
void print_char_arr(const char arr[]) {
  for (int i = 0; arr[i] != 0; i++) {
    printf("%c", arr[i]);
  }
}

int compare_string(const char arr1[],
  const char arr2[]) {
  int i = 0;
  int equal = 1;
  while (arr1[i] != 0 || arr2[i] != 0) {
    if (arr1[i] != arr2[i]) {
      equal = 0;
      break;
    } else {
      i++;
    }
  }
  return equal;
}

int get_word(char secret[]) {
  // check if file exists first and is readable
  FILE * fp = fopen(WORDLIST_FILENAME, "rb");
  if (fp == NULL) {
    fprintf(stderr, "No such file or directory: %s\n", WORDLIST_FILENAME);
    return 1;
  }

  // get the filesize first
  struct stat st;
  stat(WORDLIST_FILENAME, & st);
  long int size = st.st_size;

  do {
    // generate random number between 0 and filesize
    long int random = (rand() % size) + 1;
    // seek to the random position of file
    fseek(fp, random, SEEK_SET);
    // get next word in row ;)
    int result = fscanf(fp, "%*s %20s", secret);
    if (result != EOF)
      break;
  } while (1);

  fclose(fp);

  return 0;
}

int is_word_guessed(const char secret[],
  const char letters_guessed[]) {
  int guessed = 1;
  for (int i = 0; secret[i] != 0; i++) {
    int found = 0;
    for (int j = 0; letters_guessed[j] != 0; j++) {
      if (secret[i] == letters_guessed[j]) {
        found = 1;
        break;
      }
    }
    if (found == 0) {
      guessed = 0;
      break;
    }
  }
  return guessed;
}

void get_guessed_word(const char secret[],
  const char letters_guessed[], char guessed_word[]) {
  int i = 0;
  while (secret[i] != 0) {
    guessed_word[i] = '_';
    i++;
  }
  guessed_word[i] = 0;

  for (int i = 0; letters_guessed[i] != 0; i++) {
    for (int j = 0; secret[j] != 0; j++) {
      if (letters_guessed[i] == secret[j]) {
        guessed_word[j] = letters_guessed[i];
      }
    }
  }
}

void get_available_letters(const char letters_guessed[], char available_letters[]) {
  int offset = 0;
  int last_idx = 0;
  for (int i = 0; i <= 'z' - 'a'; i++) {
    int ascii_numb = i + 'a';
    int found = 0;
    for (int j = 0; letters_guessed[j] != 0; j++) {
      if (letters_guessed[j] == ascii_numb) {
        found = 1;
        break;
      }
    }
    if (found) {
      offset++;
      continue;
    } else {
      available_letters[i - offset] = ascii_numb;
    }
    last_idx = i - offset;
  }
  // put 0 to the end of array
  available_letters[last_idx + 1] = 0;
}

void win() {
  printf("Congratulations, you won!\n");
}

void hangman(const char secret[]) {
  int n = 0;
  int attempts;
  char letters_guessed[30];
  char guessed_word[30];
  char prev_guessed_word[30];
  char available_letters[30];
  char letters[30];
  char letter;
  letters_guessed[0] = 0;
  //count the length of the secret word
  while (secret[n] != 0) {
    n++;
  }
  //determine number of attempts
  attempts = n < 6 ? 6 : n;

  printf("\n+---+---+---+---+---+\n");
  get_guessed_word(secret, "", prev_guessed_word);
  printf("Welcome to the game, Hangman!\n");
  printf("I am thinking of a word that is %d letters long: ", n);
  print_char_arr(prev_guessed_word);
  printf("\n");
  while (attempts && !is_word_guessed(secret, letters_guessed)) {
    get_available_letters(letters_guessed, available_letters);
    printf("\n+---+---+---+---+---+\n");
    printf("You have %d guesses left.\n", attempts);
    printf("Available letters: ");
    print_char_arr(available_letters);
    printf("\nPlease guess a letter: ");
    scanf("%s", letters);

    // check if user`s output is only a letter
    if (letters[1] == 0) {
      letter = letters[0];
      if (letter >= 'A' && letter <= 'Z') { //transfrom captial letters to small
        letter += ('a' - 'A');
      } else if (letter < 'a' || letter > 'z') { //check for valid letter
        printf("Oops! '%c' is not a valid letter.\n", letter);
        continue;
      }
      //check if the letter is used 
      int i = 0;
      int used = 0;
      while (letters_guessed[i] >= 'a' && letters_guessed[i] <= 'z') {
        if (letter == letters_guessed[i]) {
          printf("Oops! the letter '%c' is used.\n", letter);
          used = 1;
          break;
        }
        i++;
      }
      // if letter unused add it to array
      if (!used) {
        letters_guessed[i] = letter;
        get_guessed_word(secret, letters_guessed, guessed_word);
      } else {
        continue;
      }
      //if guessed letter is incorrect then guessed word is the same
      if (compare_string(prev_guessed_word, guessed_word)) {
        printf("Oops! The letter '%c' is not in my word: ", letter);
        print_char_arr(guessed_word);

        printf("\n");
        attempts--;
      } else {
        printf("'%c' was a good guess: ", letter);
        print_char_arr(guessed_word);
        printf("\n");
        //update previous guessed word
        get_guessed_word(secret, letters_guessed, prev_guessed_word); //update previous guessed word
      }

    }
    //check if word is exactly 'n' letters
    else if (letters[n] == 0 && letters[n - 1] != 0) {
      if (compare_string(secret, letters)) {
        win();
        break;
      } else {
        printf("Sorry, bad guess. The word was: ");
        print_char_arr(secret);
        printf("\n");
        break;
      }
    } else {
      printf("Please enter the word with %d letters\n", n);
    }

    // check for win condition
    if (compare_string(secret, guessed_word)) {
      win();
      break;
    }
  }

  //run out of attempts
  if (!attempts) {
    printf("\n+---+---+---+---+---+\n");
    printf("Sorry, you ran out of guesses. The word was ");
    print_char_arr(secret);
    printf(".\n");
  }
}

int main() {
  srand(time(NULL));
  char secret[30];
  char output = 0;
  while (1) {
    get_word(secret);
    //print_char_arr(secret);
    //printf("\n");
    hangman(secret);
    printf("Play again? [y/n]: ");
    scanf("%c", & output); //buffer scanf
    scanf("%c", & output);
    if (output != 'y') {
      break;
    }
  }
  return 0;

}