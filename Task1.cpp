#include <iostream>
#include <string>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
struct Window
{
    string title;
    string color;
    int size;
    Window *next;
    Window *prev;
};
class WindowManager
{
    Window *head;
public:
    WindowManager()
    {
        head = NULL;
    }
    string createWindow(string t, string c)
    {
        Window *newNode = new Window();
        newNode->title = t;
        newNode->color = c;
        newNode->size = 400;
        newNode->next = head;
        newNode->prev = NULL;
        if (head != NULL)
        {
            head->prev = newNode;
        }
        head = newNode;
        return "{\"status\":\"ok\",\"msg\":\"Window Created\"}";
    }
    string display()
    {
        if (head == NULL)
        {
            return "{\"status\":\"ok\",\"windows\":[],\"count\":0}";
        }
        string json = "[";
        Window *temp = head;
        int pos = 0;
        while (temp != NULL)
        {
            if (pos > 0) json += ",";
            json += "{";
            json += "\"title\":\"" + temp->title + "\",";
            json += "\"color\":\"" + temp->color + "\",";
            json += "\"size\":" + to_string(temp->size) + ",";
            json += "\"isActive\":" + string(temp == head ? "true" : "false");
            json += "}";
            temp = temp->next;
            pos++;
        }
        json += "]";
        return "{\"status\":\"ok\",\"windows\":" + json + ",\"count\":" + to_string(pos) + "}";
    }

    string activate(string t)
    {
        if (head == NULL)
        {
            return "{\"status\":\"error\",\"msg\":\"No Windows\"}";
        }
        Window *temp = head;
        while (temp != NULL)
        {
            if (temp->title == t)
            {
                if (temp == head)
                {
                    return "{\"status\":\"ok\",\"msg\":\"Already Active\"}";
                }
                temp->prev->next = temp->next;
                if (temp->next != NULL)
                {
                    temp->next->prev = temp->prev;
                }
                temp->next = head;
                temp->prev = NULL;
                head->prev = temp;
                head = temp;
                return "{\"status\":\"ok\",\"msg\":\"Window Activated\"}";
            }
            temp = temp->next;
        }
        return "{\"status\":\"error\",\"msg\":\"Window Not Found\"}";
    }

    string resize(string t, int s)
    {
        Window *temp = head;
        while (temp != NULL)
        {
            if (temp->title == t)
            {
                temp->size = s;
                return "{\"status\":\"ok\",\"msg\":\"Window Resized\"}";
            }
            temp = temp->next;
        }
        return "{\"status\":\"error\",\"msg\":\"Window Not Found\"}";
    }

    string deleteWindow(string t)
    {
        if (head == NULL)
        {
            return "{\"status\":\"error\",\"msg\":\"No Windows\"}";
        }
        Window *temp = head;
        while (temp != NULL)
        {
            if (temp->title == t)
            {
                if (temp == head)
                {
                    head = head->next;
                    if (head != NULL)
                    {
                        head->prev = NULL;
                    }
                }
                else
                {
                    temp->prev->next = temp->next;
                    if (temp->next != NULL)
                    {
                        temp->next->prev = temp->prev;
                    }
                }
                delete temp;
                return "{\"status\":\"ok\",\"msg\":\"Window Deleted\"}";
            }
            temp = temp->next;
        }
        return "{\"status\":\"error\",\"msg\":\"Window Not Found\"}";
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
    WindowManager wm;
    string line;

    cout << "{\"status\":\"ready\"}" << endl;
    cout.flush();

    while (getline(cin, line))
    {
        if (line.empty()) continue;

        stringstream ss(line);
        string cmd, a1, a2, a3;
        getline(ss, cmd, '|');
        getline(ss, a1, '|');
        getline(ss, a2, '|');
        getline(ss, a3, '|');

        string result = "";

        if (cmd == "1")
        {
            result = wm.createWindow(a1, a2);
        }
        else if (cmd == "2")
        {
            result = wm.activate(a1);
        }
        else if (cmd == "3")
        {
            result = wm.resize(a1, stoi(a2));
        }
        else if (cmd == "4")
        {
            result = wm.deleteWindow(a1);
        }
        else if (cmd == "5")
        {
            result = wm.display();
        }
        else
        {
            result = "{\"status\":\"error\",\"msg\":\"Unknown command\"}";
        }

        cout << result << endl;
        cout.flush();
    }
    return 0;
}