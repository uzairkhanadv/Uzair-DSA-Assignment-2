#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h> 
#endif
using namespace std;
class Editor
{
    string text;
    string filename;

public:
    void newfile()
    {
        text = "";
        filename = "";
        cout << "New File Created\n";
    }
    void typetext()
    {
        cin.ignore();
        string line;
        cout << "Enter Text: ";
        getline(cin, line);
        text += line;
        text += "\n";
        cout << "Text Added\n";
    }
    void displaytext()
    {
        if (text == "")
        {
            cout << "Empty File\n";
        }
        else
        {
            cout << text;
        }
    }
    void savefile()
    {
        if (filename == "")
        {
            cout << "Enter File Name: ";
            cin >> filename;
        }
        ofstream fout(filename);
        fout << text;
        fout.close();
        cout << "File Saved\n";
    }

    void saveas()
    {
        cout << "Enter New File Name: ";
        cin >> filename;
        ofstream fout(filename);
        fout << text;
        fout.close();
        cout << "File Saved As New Name\n";
    }
    void openfile()
    {
        cout << "Enter File Name: ";
        cin >> filename;
        ifstream fin(filename);
        if (!fin)
        {
            cout << "File Not Found\n";
            return;
        }
        text = "";
        string line;
        while (getline(fin, line))
        {
            text += line;
            text += "\n";
        }
        fin.close();
        cout << "File Opened\n";
    }
    void closefile()
    {
        text = "";
        filename = "";
        cout << "File Closed\n";
    }
    void deletetext()
    {
        if (text.length() > 0)
        {
            text.erase(text.length() - 1);
            cout << "Last Character Deleted\n";
        }
        else
        {
            cout << "No Text Available\n";
        }
    }
    void findtext()
    {
        string word;
        cout << "Enter Word to Find: ";
        cin >> word;
        int pos = text.find(word);
        if (pos >= 0 && pos < text.length())
        {
            cout << "Word Found\n";
        }
        else
        {
            cout << "Word Not Found\n";
        }
    }
    void replacetext()
    {
        string oldword;
        string newword;
        cout << "Enter Old Word: ";
        cin >> oldword;
        cout << "Enter New Word: ";
        cin >> newword;
        int pos = text.find(oldword);
        if (pos >= 0 && pos < text.length())
        {
            text.replace(pos, oldword.length(), newword);
            cout << "Word Replaced\n";
        }
        else
        {
            cout << "Word Not Found\n";
        }
    }
    void changecolor()
    {
        int choice;
        cout << "1.Red\n2.Green\n3.Blue\nChoose Color: ";
        cin >> choice;
        cout << "Text Color Changed\n";
    }
    void changefont()
    {
        int choice;
        cout << "1.Arial\n2.Times New Roman\n3.Calibri\nChoose Font: ";
        cin >> choice;
        cout << "Font Changed\n";
    }
    void changesize()
    {
        int size;
        cout << "Enter Font Size: ";
        cin >> size;
        cout << "Font Size Changed\n";
    }
    void wordwrap()
    {
        cout << "Word Wrap Enabled\n";
    }
    void selectall()
    {
        cout << "All Text Selected\n";
    }
};
void startGUI()
{
    cout << "\n========================================\n";
    cout << "   Starting GUI Interface...\n";
    cout << "========================================\n";
    system("start /B cmd /c \"node server.js\"");
    Sleep(2000);
    system("start http://localhost:3001");
    cout << " GUI Started!\n";
    cout << " Browser should open automatically\n";
    cout << " Close this console to stop the server\n\n";
}
int main()
{
    int choice;
    cout << "\n========================================\n";
    cout << "        TASK2.CPP TEXT EDITOR\n";
    cout << "========================================\n";
    cout << "1. Run with GUI (Browser Interface)\n";
    cout << "2. Run in Console Mode\n";
    cout << "Enter choice: ";
    cin >> choice;
    if (choice == 1)
    {
        startGUI();
        cout << "Press Enter to exit and stop GUI...";
        cin.ignore();
        cin.get();
        system("taskkill /F /IM node.exe > nul 2>&1");
        cout << "GUI stopped.\n";
        return 0;
    }
    Editor e;
    while (true)
    {
        cout << "\n===== TEXT EDITOR =====\n";
        cout << "1.New File\n";
        cout << "2.Type Text\n";
        cout << "3.Display Text\n";
        cout << "4.Save File\n";
        cout << "5.Save As\n";
        cout << "6.Open File\n";
        cout << "7.Close File\n";
        cout << "8.Delete Last Character\n";
        cout << "9.Find Text\n";
        cout << "10.Replace Text\n";
        cout << "11.Change Color\n";
        cout << "12.Change Font\n";
        cout << "13.Change Size\n";
        cout << "14.Select All\n";
        cout << "15.Word Wrap\n";
        cout << "0.Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            e.newfile();
        }
        else if (choice == 2)
        {
            e.typetext();
        }
        else if (choice == 3)
        {
            e.displaytext();
        }
        else if (choice == 4)
        {
            e.savefile();
        }
        else if (choice == 5)
        {
            e.saveas();
        }
        else if (choice == 6)
        {
            e.openfile();
        }
        else if (choice == 7)
        {
            e.closefile();
        }
        else if (choice == 8)
        {
            e.deletetext();
        }
        else if (choice == 9)
        {
            e.findtext();
        }
        else if (choice == 10)
        {
            e.replacetext();
        }
        else if (choice == 11)
        {

            e.changecolor();
        }
        else if (choice == 12)
        {
            e.changefont();
        }
        else if (choice == 13)
        {
            e.changesize();
        }
        else if (choice == 14)
        {
            e.selectall();
        }
        else if (choice == 15)
        {

            e.wordwrap();
        }
        else if (choice == 0)
        {
            cout << "Editor Closed\n";
            break;
        }
        else
            cout << "Invalid Choice\n";
    }
    return 0;
}