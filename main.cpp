#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

using namespace std;

class Task {
private:
    string name_task;
    char status = 'N';

public:
    Task(string name) {
        this->name_task = name;
    }

    void PrintTask() {
        cout << name_task << "\t status: " << status << endl;
    }

    void changeTask(string name) {
        this->name_task = name;
    }

    int changeStatus(char status) {
        if (status == 'C'){ this->status = status; return 1; }
        cout << "Статус таким быть не может" << endl;
        return 0;
    }
};

void addTask(vector<Task>& tasks);

int removeTask(vector<Task>& tasks);

int changeTask(vector<Task>& tasks);

int mark_a_task(vector<Task>& tasks);

void show_my_tasks(vector<Task>& tasks);


int main() {
    system("clear");

    setlocale(LC_ALL, "Rus");

    char activeProgram;

    vector<Task> tasks;

    cout << "Добро пожаловать в to-do list!" << endl;
    cout << "Начать работу? s/e: " << endl;

    cin >> activeProgram;

    while (activeProgram != 'e' && activeProgram != 's') {
        cout << "введите s или e" << endl;
        cin >> activeProgram;
    }

    while (activeProgram != 'e') {

        cout << "=====================================" << endl;

        cout << "0 - мой список задач" << endl;
        cout << "1 - добавить задачу" << endl;
        cout << "2 - удалить задачу" << endl;
        cout << "3 - изменить задачу" << endl;
        cout << "4 - отметить задачу как выполненную" << endl;
        cout << "5 - выйти из меню" << endl;

        cout << "=====================================" << endl;

        cin >> activeProgram;

        char con = 'n'; // нужен для выхода из кейса
        switch (activeProgram) {

            case '0':
                system("clear");
                while (con != 'e') {
                    cout << "Кол-во задач " << tasks.size() << ":" << endl;
                    show_my_tasks(tasks);
                    cout << "Для выхода из категории, нажмите 'e'" << endl;
                    cin >> con;
                    cin.clear();
                }
                system("clear");
                continue;

            case '1':
                system("clear");
                while (con != 'e') {
                    addTask(tasks);
                    cout << "Для выхода из категории, нажмите 'e', для продолжения работы - 'c'" << endl;
                    cin >> con;
                    cin.clear();
                }
                system("clear");
                continue;

            case '2':
                system("clear");
                while (con != 'e') {
                    if (removeTask(tasks) == 1) {
                        cout << "Задача была успешно удалена" << endl;
                    }
                    else if (removeTask(tasks) == 2) { cout << "вы вышли из цикла" << endl;}
                    else { cout << "Ошибка" << endl; }

                    cout << "Для выхода из категории, нажмите 'e', для продолжения работы - 'c'" << endl;
                    cin >> con;
                    cin.clear();
                }
                system("clear");
                continue;

            case '3':
                system("clear");
                while (con != 'e') {
                    if (changeTask(tasks) == 1) {
                        cout << "Задача была успешно изменена!" << endl;
                    }

                    else if (changeTask(tasks) == 2) { cout << "вы вышли из цикла" << endl;}

                    else {
                        cout << "Ошибка :(" << endl;
                    }
                    cout << "Для выхода из категории, нажмите 'e', для продолжения работы - 'c'" << endl;
                    cin >> con;
                    cin.clear();
                }
                system("clear");
                continue;

            case '4':
                system("clear");
                while (con != 'e') {
                    show_my_tasks(tasks);
                    if (mark_a_task(tasks) == 1) {
                        cout << "Статус изменен корректно" << endl;
                    }

                    else if (mark_a_task(tasks) == 2) {  cout << "вы вышли из цикла" << endl; }

                    else {
                        cout << "Ошибка :(" << endl;
                    }
                    cout << "Для выхода из категории, нажмите 'e', для продолжения работы - 'c'" << endl;
                    cin >> con;
                    cin.clear();
                }
                system("clear");
                continue;

            case '5':
                cout << "Нажмите e если подтверждаете действие, s если отказываетесь: " << endl;
                cin >> activeProgram;
                system("clear");
                continue;

        }
    }

    cout << "Работа завершена" << endl;
    system("clear");
    return 0;
}

void addTask(vector<Task>& tasks) {
    cout << "Задача: " << endl;
    string name;

    cin.ignore();
    getline(cin, name);

    if (name != "") {
        Task task(name);
        tasks.push_back(task);
        cout << "Задача добавлена" << endl;
    }
    else {cout << "Задача не может быть пустой" << endl;}

}

void show_my_tasks(vector<Task>& tasks) {
    for (int i = 0; i < tasks.size(); ++i) {
        cout << i + 1 << "\t";
        tasks.at(i).PrintTask();
    }
}

int removeTask(vector<Task>& tasks) {

    int indexTask;
    cout << "Какую задачу удалить: " << endl;
    show_my_tasks(tasks);
    cout << "Для выхода нажмите ноль (0)" << endl;
    cin >> indexTask;
    if ((indexTask - 1) < tasks.size() && (indexTask - 1) >= 0) {
        tasks.erase(tasks.begin() + (indexTask - 1));
        return 1;
    }
    else if (indexTask == 0) {
        return 2;
    }
    cout << "Номера такой задачи нет :(" << endl;
    return 0;
}

int changeTask(vector<Task>& tasks) {
    show_my_tasks(tasks);
    int indexTask;
    cout << "выберите номер задачи" << endl;
    cin >> indexTask;
    cout << "Для выхода нажмите ноль (0)" << endl;
    if ((indexTask - 1) >= 0 && (indexTask - 1) < tasks.size() ) {
        string name;
        cout << "Изменить на: ";

        cin.ignore();
        getline(cin, name);

        tasks.at(indexTask - 1).changeTask(name);
        return 1;
    }

    else if (indexTask == 0) { return 2; }


        cout << "Номера такой задачи нет :(" << endl;
        return 0;


}

int mark_a_task(vector<Task>& tasks) {
    int indexTask;
    cout << "выберите номер задачи" << endl;
    cin >> indexTask;
    cout << "Для выхода нажмите ноль (0)" << endl;
    if ((indexTask - 1) >= 0 && (indexTask - 1) < tasks.size() ) {
        char status;
        cout << "Выберите статус" << endl;
        cout << "Выполнен - C" << endl;
        cin >> status;

        if (tasks.at(indexTask - 1).changeStatus(status)) {
            return 1;
        }

        else if (indexTask == 0) { return 2; }

    }
        cout << "Номера такой задачи нет :(" << endl;
        return 0;

}