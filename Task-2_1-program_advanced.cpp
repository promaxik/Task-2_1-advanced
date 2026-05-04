#include <iostream>
#include <exception>

class smart_array {
private:
    int* arr = nullptr;
    int arr_size{};
    int number_filled_items{ 0 };
public:
    smart_array(int arr_size) : arr{ new int[arr_size] {} }, arr_size{ arr_size } {
        if (arr_size <= 0) {
            throw std::invalid_argument("Ошибка: размер должен быть положительным!");
        }
    }
    void add_element(int number) {
        if (number_filled_items + 1 > arr_size) {
            throw std::exception("Ошибка: количество элементов больше количества элементов, на которое выделена память!");
        }
        arr[number_filled_items] = number;
        number_filled_items += 1;
    }
    int get_element(int index) const{
        if ((index<0) || (index>number_filled_items)) {
            throw std::out_of_range("Ошибка: некорректный индекс!");
        }
        return arr[index];
    }
    ~smart_array() {
        if (arr != nullptr) {
            delete[] arr;
        }
    }
};

int main(){
    try {
        smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);
        arr.add_element(14);
        arr.add_element(15);
        std::cout << arr.get_element(1) << std::endl;
    }
    catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
    return 0;
}


