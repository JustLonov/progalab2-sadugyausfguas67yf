#include <iostream>
#include <Windows.h>
#include <random>
#include <chrono>
#include <algorithm>
#include <cmath>
//Тут делаем случайный массив (задание 1)
void genRandomArray(int arr[]) {

	std::mt19937 gen(std::random_device{}());
	std::uniform_int_distribution<> d(-99, 99);

	for (int i = 0; i < 100; i++) {
		arr[i] = d(gen);
	}
	//Это для проверки
	//for (int num : arr) std::cout << num << ' ';
}
//Тут даем пользователю сделать свой массив (задание 1)
int genManualArray(int arr[]) {
	int n;
	while (true) {
		std::cout << "Введите число N (размер массива): ";
		if (!(std::cin >> n)) {
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			std::cout << "Это не число" << std::endl;
			continue;
		}
		else { break; }
	}
	if (n == 0) n = 1;
	if (n < 0) n = 1;
	if (n > 100) n = 100;
	std::cout << "Введите " << n << " целых чисел через пробел: " << std::endl;
	for (int i = 0; i < n; i++) std::cin >> arr[i];

	return n;
}
//Принцип, как в гене ручного массива, тока тут для выбора пункта менюшки
int readMenuNum(const char* line) {
	int n;
	while (true) {
		std::cout << line;
		if (!(std::cin >> n)) {
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			std::cout << "Это не число" << std::endl;
			continue;
		}
		else { break; }
	}
	return n;
}
//Тут копируем, чтоб не сортировать один и тот же массив по куче раз
void copyArray(const int src[], int dst[], int n) {
	for (int i = 0; i < n; i++) dst[i] = src[i];
}
//Пузырьки (задание 2)
void bubbleSort(int arr[]) {
	int n = 100;
	bool swapped;
	for (int i = 0; i < n - 1; ++i) {
		swapped = false;
		for (int j = 0; j < n - i - 1; ++j) {
			if (arr[j] > arr[j + 1]) {
				std::swap(arr[j], arr[j + 1]);
				swapped = true;
			}
		}
		if (!swapped)
			break;
	}
}
//Шейкер (задание 2)
void shakerSort(int arr[]) {
	int left = 0;
	int right = 99;
	int lastSwap;

	while (left < right) {
		lastSwap = left;
		for (int i = left; i < right; ++i) {
			if (arr[i] > arr[i + 1]) {
				std::swap(arr[i], arr[i + 1]);
				lastSwap = i;
			}
		}
		right = lastSwap;
		lastSwap = right;
		for (int i = right; i > left; --i) {
			if (arr[i] < arr[i - 1]) {
				std::swap(arr[i], arr[i - 1]);
				lastSwap = i;
			}
		}
		left = lastSwap;
	}
}
//Вставки (задание 2)
void insertionSort(int arr[]) {
	int n = 100;
	for (int i = 1; i < n; ++i) {
		int key = arr[i];
		int j = i - 1;

		while (j >= 0 && arr[j] > key) {
			arr[j + 1] = arr[j];
			j = j - 1;
		}
		arr[j + 1] = key;
	}
}
//Селекция (задание 2)
void selectionSort(int arr[]) {
	int n = 100;
	for (int i = 0; i < n - 1; i++) {
		int minIndex = i;
		for (int j = i + 1; j < n; j++) {
			if (arr[j] < arr[minIndex]) {
				minIndex = j;
			}
		}
		if (minIndex != i) {
			std::swap(arr[i], arr[minIndex]);
		}
	}
}
//Быстрый (задание 2)
void quickSort(int arr[], int lo, int hi) {
	if (lo >= hi) return;
	int pivot = arr[hi];
	int i = lo;
	for (int j = lo; j < hi; j++) {
		if (arr[j] <= pivot) {
			int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
			i++;
		}
	}
	int t = arr[i]; arr[i] = arr[hi]; arr[hi] = t;
	quickSort(arr, lo, i - 1);
	quickSort(arr, i + 1, hi);
}
//Обёртка быстрого сорта
void quickSortWrap(int arr[]) {
	quickSort(arr, 0, 99);
}
//Подсчет времени (навайбкожено, подправлено мною)
void measureSortTime(const char* name, void (*sortFn)(int[]), const int base[], int work[]) {
	copyArray(base, work, 100);

	auto t1 = std::chrono::steady_clock::now();
	sortFn(work); 
	auto t2 = std::chrono::steady_clock::now();

	auto us = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
	std::cout << name << ": " << us << " us";

	if (!std::is_sorted(work, work + 100)) std::cout << " ОШИБКА! МАССИВ НЕ ОТСОРТИРОВАН!";
	std::cout << '\n';
}
//Линейный поиск
int linearSearch(int arr[], int target) {
	for (int i = 0; i < 100; ++i) if (arr[i] == target) return i;
	return -1; 
}
//Бинарный поиск
int binarySearch(int arr[], int target) {
	int left = 0;
	int right = 99;
	while (left <= right) {
		int mid = left + (right - left) / 2;
		if (arr[mid] == target) return mid;
		else if (arr[mid] > target) right = mid - 1;
		else left = mid + 1;
	}
	return -1;
}
//Подсчет времени поисков (косарь для большей чистоты)
void measureSearch(const char* name, int (*searchFn)(int[], int), int arr[], int target) {
	const int cycles = 1000;
	volatile int sink = 0;
	auto t1 = std::chrono::steady_clock::now();
	for (int r = 0; r < cycles; r++) sink = searchFn(arr, target);
	auto t2 = std::chrono::steady_clock::now();
	auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count();
	std::cout << name << ": " << ns / cycles << " ns (среднее по " << cycles << " циклам)\n";
}
//Подсчет времени обменов (косарь для большей чистоты)
void measureSwap(int arr[], int i, int j) {
	const int cycles = 1000;
	volatile int sink = 0;
	auto t1 = std::chrono::steady_clock::now();
	for (int r = 0; r < cycles; r++) {
		std::swap(arr[i], arr[j]);
		sink = arr[i]; //чтение мешает оптимизатору выкинуть обмены
	}
	auto t2 = std::chrono::steady_clock::now();
	auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count();
	std::cout << "Обмен элементов: " << ns / cycles << " ns (среднее по " << cycles << " циклам)\n";
}
//Мин/макс
void minMax(const int base[], int work[]) {
	const int RUNS = 1000;
	volatile int sink = 0;
	int minVal = base[0], maxVal = base[0];
	//1) линейный поиск по неотсортированному
	auto t1 = std::chrono::steady_clock::now();
	for (int r = 0; r < RUNS; r++) {
		minVal = base[0]; maxVal = base[0];
		for (int i = 1; i < 100; i++) {
			if (base[i] < minVal) minVal = base[i];
			if (base[i] > maxVal) maxVal = base[i];
		}
		sink = minVal + maxVal;
	}
	auto t2 = std::chrono::steady_clock::now();
	auto nsLinear = std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count() / RUNS;
	std::cout << "Минимум: " << minVal << ", максимум: " << maxVal << '\n';
	std::cout << "Линейный поиск (неотсортированный): " << nsLinear << " ns\n";
	//2) по отсортированному:
	copyArray(base, work, 100);
	quickSort(work, 0, 99);
	auto t3 = std::chrono::steady_clock::now();
	for (int r = 0; r < RUNS; r++) {
		minVal = work[0];
		maxVal = work[99];
		sink = minVal + maxVal;
	}
	auto t4 = std::chrono::steady_clock::now();
	auto nsSorted = std::chrono::duration_cast<std::chrono::nanoseconds>(t4 - t3).count() / RUNS;
	std::cout << "В отсортированном (arr[0] и arr[99]): " << nsSorted << " ns\n";
}
//Среднее мин/макс + индексы всех таких элементов (задание 4)
void avgMinMax(int arr[]) {
	int minVal = arr[0], maxVal = arr[0];
	for (int i = 1; i < 100; i++) {
		if (arr[i] < minVal) minVal = arr[i];
		if (arr[i] > maxVal) maxVal = arr[i];
	}
	int avg = (int)std::round((minVal + maxVal) / 2.0);
	std::cout << "Мин: " << minVal << ", макс: " << maxVal << ", среднее (округл.): " << avg << '\n';

	const int RUNS = 1000;
	volatile int sink = 0;
	int count = 0;
	auto t1 = std::chrono::steady_clock::now();
	for (int r = 0; r < RUNS; r++) {
		count = 0;
		for (int i = 0; i < 100; i++) if (arr[i] == avg) count++;
		sink = count;
	}
	auto t2 = std::chrono::steady_clock::now();
	auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count() / RUNS;

	bool found = false;
	std::cout << "Индексы: ";
	for (int i = 0; i < 100; i++) {
		if (arr[i] == avg) {
			std::cout << i << ' ';
			found = true;
		}
	}
	if (!found) std::cout << "Подходящих значений не найдено" << '\n';
	std::cout << "\nКоличество: " << count << '\n';
	std::cout << "Время поиска: " << ns << " ns (среднее по " << RUNS << " прогонам)\n";
}
//Сколько элементов меньше a
int countLess(int arr[], int a) {
	int left = 0, right = 100;
	while (left < right) {
		int mid = left + (right - left) / 2;
		if (arr[mid] < a) left = mid + 1;
		else right = mid;
	}
	return left;
}
//Сколько элементов больше b
int countGreater(int arr[], int b) {
	int left = 0, right = 100;
	while (left < right) {
		int mid = left + (right - left) / 2;
		if (arr[mid] <= b) left = mid + 1;
		else right = mid;
	}
	return 100 - left;
}
//Индивидуальное задание
void individualTask(int arr[]) {
	int x = readMenuNum("Введите значение для увеличения чётных элементов: ");
	for (int i = 0; i < 100; i++) {
		if (arr[i] % 2 == 0) arr[i] += x; //чётность по ЗНАЧЕНИЮ элемента
		else arr[i] /= 2;
	}
	int count = 0;
	for (int i = 0; i < 100; i++) {
		if (arr[i] % 3 != 0 && arr[i] % 5 != 0 && arr[i] % 7 != 0 && arr[i] % 9 != 0) count++;
	}
	std::cout << "Количество элементов, не делящихся на 3, 5, 7, 9: " << count << '\n';
}
//Мейн
int main() {
	SetConsoleOutputCP(65001);

	int arr[100]; //Исходный массив
	int base[100]; //Хазе  
	int work[100]; //Как буфер
	bool sorted = false;
	for (int i = 0; i < 100; i++) arr[i] = -100;
	for (int i = 0; i < 100; i++) base[i] = -100;
	for (int i = 0; i < 100; i++) work[i] = -100;

	while (true) {
		std::cout << "\n===== МЕНЮ =====\n"
			<< "1 — случайный массив\n"
			<< "2 — ручной ввод массива\n"
			<< "3 — вывести массив\n"
			<< "4 — сортировки + замеры\n"
			<< "5 — мин/макс + замеры\n"
			<< "6 — среднее мин/макс, индексы, количество\n"
			<< "7 — количество элементов < a\n"
			<< "8 — количество элементов > b\n"
			<< "9 — бинарный vs линейный поиск\n"
			<< "10 — обмен элементов + замер\n"
			<< "11 — индивидуальное задание\n"
			<< "0 — выход\n";
		int choice = readMenuNum("Выберите пункт: ");

		switch (choice) {
		case 1:
			genRandomArray(arr);
			copyArray(arr, base, 100);
			sorted = false;
			break;
		case 2: {
			int n = genManualArray(arr);
			copyArray(arr, base, 100);
			sorted = false;
			break;
		}
		case 3:
			for (int i = 0; i < 100; i++) std::cout << arr[i] << ' ';
			break;
		case 4:
			measureSortTime("Bubble   ", bubbleSort, base, work);
			measureSortTime("Shaker   ", shakerSort, base, work);
			measureSortTime("Insertion", insertionSort, base, work);
			measureSortTime("Selection", selectionSort, base, work);
			measureSortTime("Quick    ", quickSortWrap, base, work);
			quickSort(arr, 0, 99);
			sorted = true;
			break;
		case 5:
			minMax(base, work);
			break;
		case 6:
			avgMinMax(arr);
			break;
		case 7: {
			int a = readMenuNum("Введите a: ");
			std::cout << "Элементов меньше " << a << ": " << countLess(arr, a) << '\n';
			break;
		}
		case 8: {
			int b = readMenuNum("Введите b: ");
			std::cout << "Элементов больше " << b << ": " << countGreater(arr, b) << '\n';
			break;
		}
		case 9: {
			int target = readMenuNum("Введите число для поиска: ");
			int idx = binarySearch(arr, target);
			if (idx >= 0) std::cout << "Найдено, индекс: " << idx << '\n';
			else std::cout << "Числа нет в массиве\n";
			measureSearch("Бинарный поиск", binarySearch, arr, target);
			measureSearch("Линейный поиск", linearSearch, arr, target);
			break;
		}
		case 10: {
			int i = readMenuNum("Индекс i (0..99): ");
			int j = readMenuNum("Индекс j (0..99): ");
			if (i < 0 || i > 99 || j < 0 || j > 99) {
				std::cout << "Индексы вне диапазона\n";
				break;
			}
			measureSwap(arr, i, j);
			std::swap(arr[i], arr[j]);
			if (i != j) sorted = false;
			std::cout << "Поменяли местами: arr[" << i << "]=" << arr[i]
				<< ", arr[" << j << "]=" << arr[j] << '\n';
			break;
		}
		case 11:
			individualTask(arr);
			sorted = false;
			break;
		case 0:
			return 0;
		default:
			std::cout << "Нет такого пункта\n";
		}
	}

	//Просто чекалки
	//genRandomArray(arr);
	//genManualArray(arr);
	//bubbleSort(arr);
	//shakerSort(arr);
	//insertionSort(arr);
	//selectionSort(arr);
	//quickSort(arr, 0, 99);
	//int resultIndex = binarySearch(arr, 8);

	//if (resultIndex != -1) std::cout << "Элемент " << 8 << " найден по индексу: " << resultIndex << std::endl;
	//else std::cout << "Элемент " << 8 << " не найден в массиве." << std::endl;

	//for (int num : arr) if (num != -100) std::cout << num << ' ';

	return 0;
}