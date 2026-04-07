#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <typeinfo>
#include <windows.h>
using namespace std; //объявление пространства имен std
void inputIn(istream& is, int& to) { //функция для проверки ввода
	is >> to; //ввод характеристики
	while (is.fail() || to <= 0) { //если ввод некорректен
		cout << "Введите корректное значение" << endl;
		is.clear(); //очистка потока ввода
		cin.clear();
		is.ignore(32767, '\n'); //игнорирование последнего ввода
		is >> to; //повтор
	}
}
void inputClean() { // Очистка потока ввода
	cin.clear();
	cin.ignore(32767, '\n');
}
class PrintProduction //абстрактный базовый класс "Печатная продукция"
{
protected: //поля класса
	string author; //автор
	string title; //название
	int pageCount; //кол-во страниц
	string theme; //тематика
	string* quotes; //массив цитат
public:
	// Конструкторы и деструктор
	PrintProduction() : author(""), title(""), pageCount(0), theme(""), quotes(nullptr) { //конструктор без параметров
		cout << "$ Вызван конструктор без параметров" << endl;
	}
	PrintProduction(string author, string title, int pageCount, string theme) //конструктор с параметрами
		: author(author), title(title), pageCount(pageCount), theme(theme), quotes(nullptr) {
		cout << "$ Вызван конструктор с параметрами" << endl;
	}
	PrintProduction(const PrintProduction& other) //конструктор копирования
		: author(other.author), title(other.title), pageCount(other.pageCount), theme(other.theme), quotes(new string[other.pageCount]) {
		cout << "$ Вызван конструктор копирования" << endl;
		for (int i = 0; i < pageCount; i++)
			quotes[i] = other.quotes[i];
	}
	virtual ~PrintProduction() { //деструктор
		cout << "$ Вызван деструктор" << endl;
		delete[] quotes;
	}
	//сеттеры
	void setAuthor(const string& newAuthor) {
		cout << "$ Вызван сеттер setAuthor" << endl;
		author = newAuthor;
	}
	void setTitle(const string& newTitle) {
		cout << "$ Вызван сеттер setTitle" << endl;
		title = newTitle;
	}
	void setPageCount(int newPageCount) {
		cout << "$ Вызван сеттер setPageCount" << endl;
		pageCount = newPageCount;
	}
	void settheme(const string& newTheme) {
		cout << "$ Вызван сеттер settheme" << endl;
		theme = newTheme;
	}
	//геттеры
	string getAuthor() const {
		cout << "$ Вызван геттер setAuthor" << endl;
		return author;
	}
	string getTitle() const {
		cout << "$ Вызван геттер getTitle" << endl;
		return title;
	}
	int getPageCount() const {
		cout << "$ Вызван геттер getPageCount" << endl;
		return pageCount;
	}
	string gettheme() const {
		cout << "$ Вызван геттер gettheme" << endl;
		return theme;
	}
	static void fillQuotes(PrintProduction& production, int index) { //рекурсивное заполнение массива цитат
		if (index >= production.pageCount) return; //если заполнен весь массив
		production.quotes[index] = production.generateQuote(); //заполнение текущего индекса цитатой
		fillQuotes(production, index + 1); //вызов функции для следующего индекса
	}
	friend istream& operator>>(istream& is, PrintProduction&); //перегрузка оператора ввода
	//чисто виртуальные методы
	virtual string showName() const { //метод, выводящий имя класса
		cout << "$ Вызван метод showName" << endl;
		return "";
	}
	virtual string getInfo() const { //метод, выводящий в виде строки всю информацию об объекте
		return "Тип: Печатная продукция Автор: " + author + " Название: " + title + " Кол-во страниц: " + to_string(pageCount) + " Тематика: " + theme;
	}
	//методы
	virtual void read() = 0;
	virtual string getRandomQuote() const = 0;
	virtual void openRandomPage() = 0;
	virtual string generateQuote() = 0;
};
istream& operator>>(istream& is, PrintProduction& production)
{
	cout << "Введите Автора: ";
	getline(is, production.author); //ввод автора
	cout << "Введите название: ";
	getline(is, production.title); //ввод названия
	cout << "Введите число страниц: ";
	inputIn(is, production.pageCount); //ввод числа страниц с проверкой
	production.quotes = new string[production.pageCount]; //выделение памяти для массива цитат
	PrintProduction::fillQuotes(production, 0); //рекурсивная генерация цитат
	is.ignore(32767, '\n'); //очистка ввода
	cout << "Введите тематику: ";
	getline(is, production.theme); //ввод тематики
	return is;
}
class Book : public PrintProduction { //класс-наследник Книга
public:
	Book() : PrintProduction() { cout << "$ Вызван конструктор Book без параметров" << endl; } //конструктор без параметров
	Book(string author, string title, int pageCount, string theme) //конструктор с параметрами
		: PrintProduction(author, title, pageCount, theme) {
		cout << "$ Вызван конструктор Book с параметрами" << endl;
		quotes = new string[pageCount]; //создание массива цитат
		for (int i = 0; i < pageCount; i++) { //генерация цитат
			quotes[i] = this->generateQuote();
		}
	}
	Book(const Book& other) : PrintProduction(other) { cout << "$ Вызван конструктор копирования Book" << endl; } //конструктор копирования
	~Book() { cout << "$ Вызван деструктор Book" << endl; }
	string showName() const override {
		cout << "$ Вызван метод showName Book" << endl;
		return "Книга";
	}
	string getInfo() const override {
		cout << "$ Вызван метод getInfo Book" << endl;
		return "Тип: Книга, Автор: " + author + ", Название: " + title + ", Кол-во страниц: " + to_string(pageCount) + ", Тематика: " + theme;
	}
	void read() override { //функция для вывода содержания книги
		cout << "$ Вызван метод read Book" << endl;
		cout << "Цитаты: " << endl;
		for (int i = 0; i < pageCount; i++)
			cout << i + 1 << ": " << quotes[i] << endl;
	}
	string generateQuote() { //генерация случайной цитаты
		cout << "$ Вызван метод generateQuote Book" << endl;
		string quote = "";
		for (int i = 0; i < 10; i++) //цикл по длине цитаты
			quote += static_cast<char>('A' + rand() % 26); //добавление случайной буквы английского алфавита в цитату
		return quote;
	}
	string getRandomQuote() const override { //вывод случайной цитаты с определённой страницы
		cout << "$ Вызван метод getRandomQuote Book" << endl;
		int page = 0; //запрос у пользователя номера страницы
		cout << "Введите номер страницы: ";
		inputIn(cin, page); //проверка корректности ввода
		if (page >= 1 && page <= pageCount) //проверка введенного номера страницы
			return quotes[page - 1]; //возвращение цитаты с запрошенной страницы
		else {
			cout << "Такой страницы нет в книге." << endl;
			return ""; //возвращение пустой строки, если такой страницы нет
		}
	}
	void openRandomPage() override { //функция для открытия случайной страницы
		cout << "$ Вызван метод openRandomPage Book" << endl;
		int randomPage = rand() % pageCount; //генерация случайной страницы
		cout << "Открыта случайная страница: " << randomPage + 1 << endl;
		cout << quotes[randomPage] << endl;
	}
	void PaperBurning() const { //уникальный метод
		cout << "$ Вызван уникальный метод PaperBurning для книги" << endl;
		cout << "Температура горения бумаги: 233 градуса Цельсия." << endl; //вывод температуры горения бумаги
	}
};
class Newspaper : public PrintProduction { //класс-наследник Газета
public:
	Newspaper() : PrintProduction() { cout << "$ Вызван конструктор Newspaper без параметров" << endl; } //конструктор без параметров
	Newspaper(string author, string title, int pageCount, string theme) //конструктор с параметрами
		: PrintProduction(author, title, pageCount, theme) {
		cout << "$ Вызван конструктор Newspaper с параметрами" << endl;
		quotes = new string[pageCount]; //создание массива цитат
		for (int i = 0; i < pageCount; i++) { //генерация цитат
			quotes[i] = this->generateQuote();
		}
	}
	Newspaper(const Newspaper& other) : PrintProduction(other) { cout << "$ Вызван конструктор копирования Newspaper" << endl; } //конструктор копирования
	~Newspaper() { cout << "$ Вызван деструктор Newspaper" << endl; }
	string showName() const override {
		cout << "$ Вызван метод showName Newspaper" << endl;
		return "Газета";
	}
	string getInfo() const override {
		cout << "$ Вызван метод getInfo Newspaper" << endl;
		return "Тип: Газета, Автор: " + author + ", Название: " + title + ", Кол-во страниц: " + to_string(pageCount) + ", Тематика: " + theme;
	}
	void read() override { //функция для вывода содержания газеты
		cout << "$ Вызван метод read Newspaper" << endl;
		cout << "Цитаты: " << endl;
		for (int i = 0; i < pageCount; i++)
			cout << i + 1 << ": " << quotes[i] << endl;
	}
	string generateQuote() { //генерация случайной цитаты
		cout << "$ Вызван метод generateQuote Newspaper" << endl;
		string quote = "";
		for (int i = 0; i < 10; i++) //цикл по длине цитаты
			quote += static_cast<char>('A' + rand() % 26); //добавление случайной буквы английского алфавита в цитату
		return quote;
	}
	string getRandomQuote() const override { // Извлечение случайной цитаты с определённой страницы
		cout << "$ Вызван метод getRandomQuote Newspaper" << endl;
		int page = 0; //запрос у пользователя номера страницы для получения цитаты
		cout << "Введите номер страницы: ";
		inputIn(cin, page); //используем функцию ввода с проверкой
		if (page >= 1 && page <= pageCount) //проверка введенного номера страницы
			return quotes[page - 1]; //возвращение цитаты с запрошенной страницы
		else {
			cout << "Такой страницы нет в газете." << endl;
			return ""; //возвращение пустой строки, если такой страницы нет
		}
	}
	void openRandomPage() override { //функция для открытия случайной страницы
		cout << "$ Вызван метод openRandomPage Newspaper" << endl;
		int randomPage = rand() % pageCount; //генерация случайной страницы
		cout << "Открыта случайная страница: " << randomPage + 1 << endl;
		cout << quotes[randomPage] << endl;
	}
	int newsRelevance = 1 + rand() % 23; //генерация актуальности новостей в газете
	void newsPopularity() {
		cout << "Актуальность новостей в газете: " << newsRelevance << " час(ов)" << endl;
	}
};
int main() {
	SetConsoleCP(1251); //поддержка кирилицы
	SetConsoleOutputCP(1251);
	srand(static_cast<unsigned int>(time(nullptr))); //генератор случайных чисел
	const int maxArray = 6; //максимальное количество объектов в массиве
	PrintProduction** productions = new PrintProduction * [maxArray]; //создание массива указателей на базовый класс
	int k = 0; //счётчик объектов в массиве
	int menu, menu1; //переменные для хранения выбора пользователя в меню
	do {
		//Главное меню программы
		system("CLS");
		cout << "Выберите действие:" << endl;
		cout << "1. Добавление нового объекта" << endl;
		cout << "2. Выполнение метода базового класса для всех объектов" << endl;
		cout << "3. Вывод информации для всех объектов в массиве" << endl;
		cout << "4. Выполнение уникального метода для выбранного объекта" << endl;
		cout << "5. Выход" << endl;
		cin >> menu; //ввод выбора пользователем
		cin.ignore(32767, '\n'); //очищаем буфер после ввода
		switch (menu) {
		case 1: //Добавление нового объекта
			if (k == maxArray) {
				//Проверка на достижение максимума в массиве объектов
				cout << "Достигнуто максимальное количество объектов!" << endl;
				getchar();
				break;
			}
			system("CLS");
			cout << "Выберите тип объекта:" << endl;
			cout << "1. Книга" << endl;
			cout << "2. Газета" << endl;
			cin >> menu1; //ввод типа объекта
			//Проверка типа объекта и создание соответствующего экземпляра
			cin.ignore(32767, '\n'); //очищаем буфер после ввода
			switch (menu1) {
			case 1: //Создание объекта типа Книга
				productions[k] = new Book();
				cin >> *productions[k];
				k++; //увеличиваем счётчик объектов
				getchar();
				break;
			case 2: //Создание объекта типа Газета
				productions[k] = new Newspaper();
				cin >> *productions[k];
				k++; //увеличиваем счётчик объектов
				getchar();
				break;
			default:
				inputClean();
				cout << "Некорректный ввод числа!" << endl;
				getchar();
				break;
			}
			break;
		case 2: //Выполнение метода базового класса для всех объектов
			system("CLS");
			if (k == 0) {//Проверка, есть ли объекты в массиве
				cout << "Массив объектов пуст. Необходимо сначала добавить объект." << endl;
				getchar();
				break;
			}
			cout << "Выберите метод базового класса:" << endl;
			cout << "1. Показать имя" << endl;
			cout << "2. Читать" << endl;
			cout << "3. Получить случайную цитату" << endl;
			cout << "4. Открыть на случайной странице" << endl;
			cin >> menu1; //ввод метода для выполнения
			//Выполнение выбранного метода для всех объектов массива
			switch (menu1) {
			case 1: //Вывод имени класса для всех объектов
				for (int i = 0; i < k; i++) cout << productions[i]->showName() << endl;
				getchar();
				break;
			case 2: //Чтение содержимого всех объектов
				for (int i = 0; i < k; i++) productions[i]->read();
				getchar();
				break;
			case 3: //Получение случайной цитаты из каждого объекта
				for (int i = 0; i < k; i++) cout << productions[i]->getRandomQuote() << endl;
				getchar();
				break;
			case 4: //Открытие случайной страницы в каждом объекте
				for (int i = 0; i < k; i++) productions[i]->openRandomPage();
				getchar();
				break;
			default:
				inputClean();
				cout << "Некорректный ввод числа!" << endl;
				getchar();
				break;
			}
			getchar();
			break;
		case 3: //Вывод информации для всех объектов в массиве
			system("CLS");
			if (k == 0) {
				cout << "Массив объектов пуст. Необходимо сначала добавить объект." << endl;
				getchar();
				break;
			}
			//перебор и печать информации обо всех объектах в массиве, используя цикл for и функцию getInfo()
			for (int i = 0; i < k; i++) cout << i + 1 << ". " << productions[i]->getInfo() << endl; //вывод информации по всем объектам массива в строку
			getchar();
			break;
		case 4: //Выполнение уникального метода для выбранного объекта
			system("CLS");
			if (k == 0) {
				cout << "Массив объектов пустой" << endl;
				getchar();
				break;
			}
			cout << "Выберите объект из массива:" << endl;
			for (int i = 0; i < k; i++) {
				//Перечисление всех объектов массива для выбора
				cout << i + 1 << ". " << productions[i]->showName() << endl; //вывод информации по всем объектам массива в строчку
			}
			cin >> menu1; //Ввод индекса выбранного объекта
			//Вызов уникального метода для выбранного объекта с проверкой типа объекта
			if (menu1 >= 1 && menu1 <= k) {
				if (typeid(*productions[menu1 - 1]) == typeid(Book)) {
					//Если объект является книгой, вызываем для него уникальный метод PaperBurning()
					Book* book = dynamic_cast<Book*>(productions[menu1 - 1]);
					book->PaperBurning();
					getchar();
				}
				else if (typeid(*productions[menu1 - 1]) == typeid(Newspaper)) {
					//Если объект является газетой, вызываем для неё уникальный метод newsPopularity()
					Newspaper* newspaper = dynamic_cast<Newspaper*>(productions[menu1 - 1]);
					newspaper->newsPopularity();
					getchar();
				}
			}
			else //Обработка случая некорректного ввода номера объекта
				cout << "Некорректно введён номер объекта!" << endl;
			getchar();
			break;
		case 5: //Завершение работы программы
			getchar();
			break;
		default:
			//Обработка случая некорректного ввода в главном меню
			inputClean();
			cout << "Некорректный ввод числа!" << endl;
			getchar();
			break;
		}
	} while (menu != 5);
	//Освобождение памяти
	for (int i = 0; i < k; i++) delete productions[i]; //удаление всех созданных объектов
	delete[] productions; //освобождение памяти от массива указателей
	return 0;
}