#include <iostream>
#include <thread>
#include <future>
#include <chrono>

using namespace std::chrono_literals;

// Функция "скачивания" файла
void DownloadFile(int fileNumber, int downloadTime)
{
    std::cout << "Файл " << fileNumber << " начал загрузку...\n";

    for (int i = 1; i <= downloadTime; i++)
    {
        std::this_thread::sleep_for(1s);
        std::cout << "Файл " << fileNumber << " загружается... "
            << i << " сек\n";
    }

    std::cout << "Файл " << fileNumber << " загружен!\n";
}

int main()
{
    setlocale(LC_ALL, "ru");
    auto startTime = std::chrono::steady_clock::now();

    // Запуск трёх загрузок параллельно
    std::future<void> file1 =
        std::async(std::launch::async, DownloadFile, 1, 3);

    std::future<void> file2 =
        std::async(std::launch::async, DownloadFile, 2, 5);

    std::future<void> file3 =
        std::async(std::launch::async, DownloadFile, 3, 4);

    // Основной поток работает параллельно
    for (int i = 0; i < 6; i++)
    {
        std::this_thread::sleep_for(2s);
        std::cout << "Main поток работает и не заблокирован...\n";
    }

    // Ожидание завершения всех загрузок
    file1.get();
    file2.get();
    file3.get();

    auto endTime = std::chrono::steady_clock::now();
    auto totalTime =
        std::chrono::duration_cast<std::chrono::seconds>(endTime - startTime);

    std::cout << "\nВсе файлы загружены!\n";
    std::cout << "Общее время загрузки: "
        << totalTime.count() << " секунд\n";

    system("pause");
}