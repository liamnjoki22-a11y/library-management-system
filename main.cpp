#include <iostream>
#include <limits>
#include <string>

using namespace std;

int main()
{
    int choice = -1;

    do
    {
        cout << "\n===== CAMPUS LIBRARY SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. List Books\n";
        cout << "3. Search Books\n";
        cout << "4. Register Student\n";
        cout << "5. List Students\n";
        cout << "6. Borrow Book\n";
        cout << "7. Return Book\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
            continue;
        }

        switch (choice)
        {
            case 1:
                cout << "Add Book selected.\n";
                break;

            case 2:
                cout << "List Books selected.\n";
                break;

            case 3:
                cout << "Search Books selected.\n";
                break;

            case 4:
                cout << "Register Student selected.\n";
                break;

            case 5:
                cout << "List Students selected.\n";
                break;

            case 6:
                cout << "Borrow Book selected.\n";
                break;

            case 7:
                cout << "Return Book selected.\n";
                break;

            case 0:
                cout << "Thank you for using Campus Library System!\n";
                break;

            default:
                cout << "Invalid choice. Select a number from 0 to 7.\n";
        }

    } while (choice != 0);

    return 0;
}
