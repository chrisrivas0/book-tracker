# Reading Log / Book Tracker


## Purpose
This is a simple C++ console program that helps anyone who likes reading keep track of their books. You can add books, check your total and average pages, search for a book by title, mark books as finished, and save everything to a text file so it stays there next time you open the program.


## Selected Course Topics
- **Decisions and input validation:** Uses if/else statements and checks user input so invalid menu picks, negative pages, or letters do not break the program.
- **Repetition structures:** Uses a do-while loop for the main menu and for loops to go through the saved books.
- **Functions and decomposition:** Breaks the program into smaller functions like `addBook`, `viewBooks`, `searchBook`, `markFinished`, `saveToFile`, and `loadFromFile`.
- **Arrays and searching:** Uses three parallel arrays (`titles`, `pages`, `finished`) to store book info and searches through them to find a matching title.
- **File processing:** Saves the book list to `books_log.txt` and loads it back when the program starts.


## How to Compile and Run
1. Put `main.cpp` and `books_log.txt` in the same folder on your computer.
2. Open your terminal in that folder and compile the code:
 g++ -Wall -Wextra main.cpp -o book_tracker


Run the program:
./book_tracker






























## Test Cases
#
	Input / Action
	Expected Result
	Actual Result
	Pass/Fail
	1
	Start ./book_tracker and pick option 2
	Displays the 3 loaded books and page stats
	Showed Atomic Habits, The Outsiders, and Project Hail Mary with 988 total pages and 329.333 average
	Pass
	2
	Type 9 on the main menu
	Rejects number outside 1–6 and prompts again
	Printed Invalid input. Enter a number from 1 to 6: and waited for valid input
	Pass
	3
	Pick option 3 and search Atomic Habits
	Finds the matching book and prints its details
	Printed Found: Atomic Habits (320 pages, Finished)
	Pass
	4
	Pick option 6 to save and exit
	Saves to books_log.txt, prints Goodbye!, and returns to prompt
	Printed Saved 3 book(s) to books_log.txt. and Goodbye! and returned to %
	Pass
	5
	Run ./book_tracker again and pick option 2
	Reloads saved books from books_log.txt
	Loaded all 3 books and stats from books_log.txt
	Pass
	## Known Limitations
* Searching is case-sensitive, so the title has to match exact capital letters.
* The list can only hold up to 50 books.
* Book titles cannot contain blank lines.
## Acknowledgments
* Made using basic C++ libraries (iostream, string, fstream) and fictional sample book data.
* PowerPoint presentation slides are included in this repository.