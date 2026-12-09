#include <iostream>

using namespace std;

int main() {
	int option = -1;

	while (option != 0) {
		cout << endl << "SISTEM GREENHOUSE HIDROPONIK" << endl;
		cout << "1. Kelola Greenhouse" << endl;
		cout << "2. Kelola Batch Tanam" << endl;
		cout << "3. Jadwal Panen" << endl;
		cout << "4. Proses Panen" << endl;
		cout << "5. Statistik Tanaman" << endl;
		cout << "6. Operasi dan Informasi BST" << endl;
		cout << "0. Keluar" << endl;
		cout << "Pilih menu: ";
		cin >> option;

		if (option >= 1 && option <= 6) {
			cout << endl << "Fungsi sedang dalam pengembangan" << endl;
		} else if (option == 0) {
			cout << endl << "Sampai jumpa lagi! Semoga harimu menyenangkan." << endl;
		} else {
			cout << endl << "Input tidak valid!" << endl;
		}
	}
}
