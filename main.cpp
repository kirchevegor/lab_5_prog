#include <iostream>
#include <fstream>
#include <string>
#include <cstring>

struct Book 
{
    std::string author;
    std::string title;
    std::string publisher;
    int year;
    int pages;
};

void loadBooks(Book*& books, int& count, const char* filename)
{
    std::ifstream file(filename);
    file >> count;
    books = new Book[count];
    for (int i = 0; i < count; i++) 
    {
        file >> books[i].author >> books[i].title >> books[i].publisher >> books[i].year >> books[i].pages;
    }
    file.close();
}

void printBooks(const Book* books, int count) 
{
    for (int i = 0; i < count; i++) 
    {
        std::cout << i + 1 << ". " << books[i].author << ", " << books[i].title << ", " << books[i].publisher << ", " << books[i].year << ", " << books[i].pages << " страниц" << std::endl;
    }
}

int searchBooks(const Book* books, int count, const char* value, bool byName) 
{
    for (int i = 0; i < count; i++) 
    {
        if (byName) 
        {
            if (books[i].title == value) 
            {
                return i;
            }
        } 
        else 
        {
            if (books[i].author == value) 
            {
                return i;
            }
        }
    }
    return -1;
}

void saveBooks(Book* books, int count, const char* filename) 
{
    std::ofstream file(filename);
    file << count << std::endl;
    for (int i = 0; i < count; i++) 
    {
        file << books[i].author << " " << books[i].title << " " << books[i].publisher << " " << books[i].year << " " << books[i].pages << std::endl;
    }
    file.close();
}

void addBook(Book*& books, int& count, const char* filename) 
{
    Book book;
    std::cout << "Введите ФИО автора: ";
    std::cin.ignore();
    std::getline(std::cin, book.author);
    std::cout << "Введите название книги: ";
    std::getline(std::cin, book.title);
    std::cout << "Введите издателя: ";
    std::getline(std::cin, book.publisher);
    std::cout << "Введите год издания: ";
    std::cin >> book.year;
    std::cout << "Введите количество страниц: ";
    std::cin >> book.pages;
    Book* newBooks = new Book[count + 1];

    for (int i = 0; i < count; i++) 
    {
        newBooks[i] = books[i];
    }
    newBooks[count] = book;
    delete[] books;
    books = newBooks;
    count++;
    saveBooks(books, count, filename);
}

void deleteBook(Book*& books, int& count, int index, const char* filename) 
{
    Book* newBooks = new Book[count - 1];
    for (int i = 0; i < index; i++) 
    {
        newBooks[i] = books[i];
    }
    for (int i = index; i < count - 1; i++) 
    {
        newBooks[i] = books[i + 1];
    }
    delete[] books;
    books = newBooks;
    count--;
    saveBooks(books, count, filename);
}

int main() 
{
    Book* books = nullptr;
    int count = 0;
    const char* filename = "books.txt";
    loadBooks(books, count, filename);
    while (true) 
    {
        std::cout << "\n1. Загрузить книги\n2. Вывести книги на экран\n3. Найти книгу по названию\n4. Добавить книгу\n5. Удалить книгу\n6. Сохранить книги\n7. Выйти" << std::endl;
        int choice;
        std::cin >> choice;
        switch (choice) 
        {
            case 1:
            {
                loadBooks(books, count, filename);
                break;
            }
            case 2:
            {
                std::cout << std::endl;
                printBooks(books, count);
                break;
            }
            case 3: 
            {
                std::cout << "Введите название: ";
                std::cin.ignore();
                std::string title;
                std::getline(std::cin, title);
                int index = searchBooks(books, count, title.c_str(), true);
                if (index != -1) 
                {
                    std::cout << "Книга найдена на позиции " << index + 1 << "." << std::endl;
                } 
                else 
                {
                    std::cout << "Книга не найдена" << std::endl;
                }
                break;
            }
            case 4:
            {
                addBook(books, count, filename);
                break;
            }
            case 5: 
            {
                std::cout << "Введите номер книги: ";
                int index;
                std::cin >> index;
                deleteBook(books, count, index - 1, filename);
                break;
            }
            case 6:
            {
                saveBooks(books, count, filename);
                break;
            }
            case 7:
            {
                delete[] books;
                return 0;
            }
        }
    }
};
