#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

// Создает квадратную матрицу заданного размера и заполняет её нулями.
// Выделяет память динамически (в куче) под массив указателей и строки.
int** CreateMatrix(int size) {
    int** matrix = new int* [size];         // массив указателей на строки
    for (int i = 0; i < size; i++) {
        matrix[i] = new int[size];          // выделение памяти под каждую строку
        for (int j = 0; j < size; j++) {
            matrix[i][j] = 0;
        }
    }
    return matrix;
}

// Освобождает память матрицы: сначала удаляет каждую строку, затем массив указателей.
void DeleteMatrix(int** matrix, int size) {
    if (matrix == nullptr) return;          // защита, если матрица не создана
    for (int i = 0; i < size; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

// Выводит матрицу на экран в виде таблицы (столбцы выровнены табуляцией).
void PrintMatrix(int** matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

// Записывает одну матрицу в уже открытый файл.
// ofstream& file - ссылка на файловый поток вывода, чтобы функция писала в реальный файл.
void WriteMatrix(ofstream& file, int** matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            file << matrix[i][j] << " "; // разделяем пробелом для корректного чтения
        }
        file << endl;
    }
}

// Вычисляет определитель рекурсивно, раскладывая его по первой строке (формула Лапласа).
// Для матриц 1x1 и 2x2 использует готовые формулы - база рекурсии
// long long используется, чтобы избежать переполнения при умножении.
long long determinant(int** matrix, int size) {
    if (size == 1) {
        return matrix[0][0];
    }
    if (size == 2) {
        return (long long)matrix[0][0] * matrix[1][1] - (long long)matrix[0][1] * matrix[1][0];
    }

    long long result = 0;

    // Идем по элементам первой строки
    for (int j = 0; j < size; j++) {
        // Создаем временную матрицу-минор (без 0-й строки и j-го столбца)
        int** minor = CreateMatrix(size - 1);
        for (int i = 1; i < size; i++) {
            int column = 0;
            for (int k = 0; k < size; k++) {
                if (k == j) continue;           // пропускаем вычеркиваемый столбец
                minor[i - 1][column] = matrix[i][k];
                column++;
            }
        }

        // Чередование знаков: плюс, минус, плюс, минус...
        int sign = 1;
        if (j % 2 != 0) {
            sign = -1;
        }

        // Добавляем элемент * знак * определитель минора
        result += sign * (long long)matrix[0][j] * determinant(minor, size - 1);

        DeleteMatrix(minor, size - 1); // очищаем память, выделенную под минор
    }
    return result;
}

// Задание 13: копирует в матрицу C столбцы из A или B.
// Для каждого столбца считает количество нулей в A и в B,
// и берет тот столбец, где нулей больше (при равенстве — из A).
void ZeroCounts(int** A, int** B, int** C, int size) {
    for (int j = 0; j < size; j++) {
        int zerosA = 0;
        int zerosB = 0;
        // Считаем нули в текущем столбце
        for (int i = 0; i < size; i++) {
            if (A[i][j] == 0) zerosA++;
            if (B[i][j] == 0) zerosB++;
        }
        // Копируем столбец в C
        for (int i = 0; i < size; i++) {
            if (zerosB > zerosA) {
                C[i][j] = B[i][j];
            }
            else {
                C[i][j] = A[i][j];
            }
        }
    }
}

// Читает матрицу из файла, автоматически определяя её размер.
// Возвращает матрицу или nullptr в случае ошибки.
int** ReadFromFile(const string& fileName, int& size) {
    ifstream file(fileName);
    if (!file) {
        cout << "Ошибка: не удалось открыть файл" << endl;
        return nullptr;
    }

    string line;
    int rows = 0;
    int cols = -1;          // -1 значит "ещё не определили"

    // Первый проход: проверяем структуру файла
    while (getline(file, line)) {
        stringstream ss(line);
        int number;
        int currentCols = 0;

        while (ss >> number) {
            currentCols++;
        }

        // Если поток остановился не на конце строки, в ней есть нечисловые данные
        if (!ss.eof()) {
            cout << "Ошибка: в файле есть некорректные данные (не целые числа)" << endl;
            return nullptr;
        }

        if (currentCols == 0) continue;   // пустая строка — пропускаем

        if (cols == -1) {
            cols = currentCols;           // запоминаем ширину по первой непустой строке
        }
        else if (currentCols != cols) {
            cout << "Ошибка: в строках разное количество чисел" << endl;
            return nullptr;
        }
        rows++;
    }

    // Проверка квадратности
    if (rows == 0 || rows != cols) {
        cout << "Ошибка: матрица не квадратная" << endl;
        return nullptr;
    }

    // Второй проход: читаем данные
    file.clear();
    file.seekg(0);

    int** matrix = CreateMatrix(rows);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < rows; j++) {
            file >> matrix[i][j];
        }
    }

    size = rows;
    return matrix;
}

int main()
{
    // Массивы из трех элементов для удобного хранения матриц A, B и C.
    char names[3] = { 'A', 'B', 'C' };
    int** matrixes[3] = { nullptr, nullptr, nullptr };
    int sizes[3] = { 0,0,0 }; // размер 0 означает, что матрица пока не задана

    int choice = -1;
    while (choice != 0) {
        cout << endl << "===== МЕНЮ =====" << endl;
        cout << "1 - Ввод матрицы" << endl;
        cout << "2 - Вывод матриц" << endl;
        cout << "3 - Редактировать элемент матрицы" << endl;
        cout << "4 - Определитель матрицы" << endl;
        cout << "5 - Задание 13" << endl;
        cout << "0 - Выход" << endl;

        if (!(cin >> choice)) {
            if (cin.eof()) break;    // конец ввода - выходим, чтобы не зациклиться
            cin.clear();             // сбрасываем флаг ошибки
            cin.ignore(10000, '\n'); // очищаем буфер от неверных символов
            cout << "Ошибка! Введите число" << endl;
            choice = -1;             // при ошибке cin записывает 0, возвращаем -1, чтобы остаться в меню
            continue;                // возвращаемся в начало меню
        }

        switch (choice) {
            // Пункт 1: ввод матрицы
        case 1: {
            int number;
            cout << "Выберите матрицу (1 - A, 2 - B, 3 - C): ";

            if (!(cin >> number)) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Ошибка! Введите число." << endl;
                break;
            }

            if (number < 1 || number > 3) {
                cout << "Такой матрицы нет!!" << endl;
                break;
            }
            number--; // переводим номер (1-3) в индекс массива (0-2)

            int source;
            cout << "1 - ввод с клавиатуры, 2 - ввод с файла: ";

            if (!(cin >> source)) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Ошибка! Введите число." << endl;
                break;
            }

            if (source == 1) {
                int size;
                cout << "Введите размер матрицы: ";

                if (!(cin >> size)) {
                    cin.clear(); cin.ignore(10000, '\n');
                    cout << "Ошибка! Введите число." << endl;
                    break;
                }

                if (size < 1) {
                    cout << "Размер матрицы должен быть положительным!!" << endl;
                    break;
                }
                // Удаляем старую матрицу (если была), чтобы не оставлять её в памяти
                DeleteMatrix(matrixes[number], sizes[number]);
                matrixes[number] = CreateMatrix(size);
                sizes[number] = size;

                cout << "Введите элементы по строкам:" << endl;
                for (int i = 0; i < size; i++) {
                    for (int j = 0; j < size; j++) {
                        while (!(cin >> matrixes[number][i][j])) {
                            if (cin.eof()) {        // конец ввода - освобождаем память и завершаем программу
                                for (int k = 0; k < 3; k++) DeleteMatrix(matrixes[k], sizes[k]);
                                return 0;
                            }
                            cin.clear();             // сбрасываем флаг ошибки
                            cin.ignore(10000, '\n'); // очищаем буфер
                            cout << "Ошибка! Введите число: ";
                        }
                    }
                }
            }
            else if (source == 2) {
                string fileName;
                cout << "Введите имя файла: ";
                cin >> fileName;
                int newSize = 0;

                // Пытаемся прочитать матрицу. Если ошибка - вернется nullptr.
                int** newMatrix = ReadFromFile(fileName, newSize);

                // Если чтение прошло успешно, заменяем старую матрицу новой
                if (newMatrix != nullptr) {
                    DeleteMatrix(matrixes[number], sizes[number]);
                    matrixes[number] = newMatrix;
                    sizes[number] = newSize;
                    cout << "Матрица успешно прочитана! Размер: " << newSize << "x" << newSize << endl;
                }
            }
            else {
                cout << "Неверный пункт!" << endl;
            }
            break;
        }

              // Пункт 2: вывод матриц
        case 2: {
            int destination;
            cout << "1 - вывод на экран, 2 - запись в файл: ";

            if (!(cin >> destination)) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Ошибка! Введите число." << endl;
                break;
            }

            if (destination == 1) {
                // Выводим все три матрицы на экран
                for (int k = 0; k < 3; k++) {
                    cout << "Матрица " << names[k] << ":" << endl;
                    if (sizes[k] == 0) {
                        cout << "(не задана)" << endl;
                    }
                    else {
                        PrintMatrix(matrixes[k], sizes[k]);
                    }
                }
            }
            else if (destination == 2) {
                // Записываем каждую заданную матрицу в отдельный файл
                for (int k = 0; k < 3; k++) {
                    if (sizes[k] != 0) {
                        // Формируем имя файла, например, "A_output.txt"
                        string fileName = string(1, names[k]) + "_output.txt";

                        ofstream file(fileName);
                        if (!file) {
                            cout << "Ошибка: не удалось создать файл " << fileName << endl;
                            continue; // переходим к следующей матрице
                        }

                        // Вызываем функцию записи матрицы в открытый файл
                        WriteMatrix(file, matrixes[k], sizes[k]);
                        cout << "Матрица " << names[k] << " записана в файл " << fileName << endl;
                    }
                }
            }
            else {
                cout << "Неверный пункт" << endl;
            }
            break;
        }

              // Пункт 3: редактирование элемента
        case 3: {
            int number;
            cout << "Выберите матрицу (1 - A, 2 - B, 3 - C): ";

            if (!(cin >> number)) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Ошибка! Введите число." << endl;
                break;
            }

            if (number < 1 || number > 3) {
                cout << "Нет такой матрицы" << endl;
                break;
            }
            number--;

            if (sizes[number] == 0) {
                cout << "Матрица не задана" << endl;
                break;
            }

            cout << "Текущая матрица:" << endl;
            PrintMatrix(matrixes[number], sizes[number]); // показываем, что редактируем

            int row, column, value;
            cout << "Введите номер строки и столбца (с 0): ";

            if (!(cin >> row) || !(cin >> column)) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Ошибка! Введите числа." << endl;
                break;
            }

            // Проверяем, что введенные индексы существуют в матрице
            if (row < 0 || row >= sizes[number] || column < 0 || column >= sizes[number]) {
                cout << "Ошибка: такого элемента нет" << endl;
                break;
            }
            cout << "Введите новое значение: ";
            if (!(cin >> value)) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Ошибка! Введите число." << endl;
                break;
            }

            matrixes[number][row][column] = value; // меняем конкретный элемент

            cout << "Матрица после изменения:" << endl;
            PrintMatrix(matrixes[number], sizes[number]); // показываем результат редактирования

            break;
        }

              // Пункт 4: определитель
        case 4: {
            int number;
            cout << "Выберите матрицу (1 - A, 2 - B, 3 - C): ";

            if (!(cin >> number)) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Ошибка! Введите число." << endl;
                break;
            }

            if (number < 1 || number > 3) {
                cout << "Нет такой матрицы" << endl;
                break;
            }
            number--;

            if (sizes[number] == 0) {
                cout << "Матрица не задана" << endl;
                break;
            }
            // Вызываем рекурсивную функцию подсчета
            cout << "Определитель = " << determinant(matrixes[number], sizes[number]) << endl;
            break;
        }

              // Пункт 5: индивидуальное задание (вариант 13)
        case 5: {
            // Проверяем, что A и B заданы и их размеры совпадают
            if (sizes[0] == 0 || sizes[1] == 0) {
                cout << "Ошибка: матрицы A и B должны быть заданы" << endl;
            }
            else if (sizes[0] != sizes[1]) {
                cout << "Ошибка: размеры A и B должны совпадать" << endl;
            }
            else {
                // Пересоздаем матрицу C с нуля, чтобы её размер точно совпадал с A и B
                DeleteMatrix(matrixes[2], sizes[2]);
                matrixes[2] = CreateMatrix(sizes[0]);
                sizes[2] = sizes[0];

                // Запускаем алгоритм заполнения и выводим результат
                ZeroCounts(matrixes[0], matrixes[1], matrixes[2], sizes[0]);
                cout << "Результат (матрица C):" << endl;
                PrintMatrix(matrixes[2], sizes[2]);
            }
            break;
        }

        case 0:
            cout << "Выход из программы" << endl;
            break;

        default:
            cout << "Неверный пункт меню" << endl;
        }
    }

    // Освобождаем память всех матриц перед выходом, чтобы не было утечек
    for (int k = 0; k < 3; k++) {
        DeleteMatrix(matrixes[k], sizes[k]);
    }
    return 0;
}
