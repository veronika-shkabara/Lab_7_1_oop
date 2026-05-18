#include <iostream>
#include <string>

using namespace std;

class Handler
{
protected:
    Handler* next;

public:
    Handler(Handler* nextHandler = nullptr)
    {
        next = nextHandler;
    }

    virtual void handleRequest(int score)
    {
        if (next)
        {
            next->handleRequest(score);
        }
    }

    virtual ~Handler() {}
};

class Teacher : public Handler
{
public:
    Teacher(Handler* nextHandler = nullptr)
        : Handler(nextHandler) {}

    void handleRequest(int score) override
    {
        if (score >= 60)
        {
            cout << "Teacher: Student passed the exam." << endl;
        }
        else
        {
            cout << "Teacher: Sending work to department head." << endl;
            Handler::handleRequest(score);
        }
    }
};

class DepartmentHead : public Handler
{
public:
    DepartmentHead(Handler* nextHandler = nullptr)
        : Handler(nextHandler) {}

    void handleRequest(int score) override
    {
        if (score >= 40)
        {
            cout << "Department Head: Student gets retake." << endl;
        }
        else
        {
            cout << "Department Head: Sending work to dean." << endl;
            Handler::handleRequest(score);
        }
    }
};

class Dean : public Handler
{
public:
    Dean(Handler* nextHandler = nullptr)
        : Handler(nextHandler) {}

    void handleRequest(int score) override
    {
        cout << "Dean: Student is expelled." << endl;
    }
};

int main()
{
    Dean* dean = new Dean();
    DepartmentHead* head = new DepartmentHead(dean);
    Teacher* teacher = new Teacher(head);

    int score;

    cout << "Enter student score: ";
    cin >> score;

    // Перевірка правильності балів те чого не було
    if (score < 0 || score > 100)
    {
        cout << "Error: score must be between 0 and 100!" << endl;

        delete teacher;
        delete head;
        delete dean;

        return 1;
    }

    teacher->handleRequest(score);

    delete teacher;
    delete head;
    delete dean;

    return 0;
}