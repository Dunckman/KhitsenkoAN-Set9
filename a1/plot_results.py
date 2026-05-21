import pandas as pd
import matplotlib.pyplot as plt
import os

def plot_data(file_path, title_suffix, output_prefix):
    if not os.path.exists(file_path):
        print(f"Файл отсуствует: {file_path}")
        return

    data = pd.read_csv(file_path)

    plt.figure(figsize=(12, 8))
    plt.plot(data['size'], data['timeStdMerge'], marker='o', label='Standard Merge Sort')
    plt.plot(data['size'], data['timeStdQuick'], marker='s', label='Standard Quick Sort')
    plt.plot(data['size'], data['timeStrMerge'], marker='^', label='String Merge Sort (LCP)')
    plt.plot(data['size'], data['timeStrQuick'], marker='d', label='Ternary String Quick Sort')
    plt.plot(data['size'], data['timeRadix'], marker='x', label='MSD Radix Sort')
    plt.plot(data['size'], data['timeRadixFb'], marker='*', label='MSD Radix (Fallback)')

    plt.title(f'Зависимость времени сортировки от количества строк ({title_suffix})')
    plt.xlabel('Количество строк')
    plt.ylabel('Среденее время (мс)')
    plt.grid(True)
    plt.legend()
    plt.savefig(f"graphs/{output_prefix}_time.png")
    plt.close()

    plt.figure(figsize=(12, 8))
    plt.plot(data['size'], data['compStdMerge'], marker='o', label='Standard Merge Sort')
    plt.plot(data['size'], data['compStdQuick'], marker='s', label='Standard Quick Sort')
    plt.plot(data['size'], data['compStrMerge'], marker='^', label='String Merge Sort (LCP)')
    plt.plot(data['size'], data['compStrQuick'], marker='d', label='Ternary String Quick Sort')
    plt.plot(data['size'], data['compRadix'], marker='x', label='MSD Radix Sort')
    plt.plot(data['size'], data['compRadixFb'], marker='*', label='MSD Radix (Fallback)')

    plt.title(f'Зависимость количества "сравнений" сортировки от количества строк ({title_suffix})')
    plt.xlabel('Количсетво строк')
    plt.ylabel('Среденее количество операций')
    plt.grid(True)
    plt.legend()
    plt.savefig(f"graphs/{output_prefix}_comparisons.png")
    plt.close()

if __name__ == "__main__":
    datasets = [
        ("data/results_random.csv", "Массив случайных строк", "plot_random"),
        ("data/results_reverse.csv", "Обратно отсортированные строки", "plot_reverse"),
        ("data/results_almost.csv", "Почти отсортированные строки", "plot_almost"),
        ("data/results_prefix.csv", "Строки с общими префиксами", "plot_prefix")
    ]

    for file_path, title, prefix in datasets:
        print(f"График для данных: {title}...")
        plot_data(file_path, title, prefix)

    print("\nВсе графики построены")