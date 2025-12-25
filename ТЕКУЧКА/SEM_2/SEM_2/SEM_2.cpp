#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double calculateDrag(double rho, double V, double S, double C_D) {
    return 0.5 * rho * V * V * S * C_D;
}

struct Aircraft {
    double m, S, T, C_L, C_D;

    Aircraft(double m, double  S, double  T, double  C_L, double C_D) : m(m), S(S), T(T), C_L(C_L), C_D(C_D) {};
    Aircraft(double m, double  T, double  C_L, double C_D) : m(m), T(T), C_L(C_L), C_D(C_D) {};
};



int main()
{
    int tusk_num = 1;
    switch (tusk_num) {
        case 1: {
            double rho, V, S, C_L;

            cout << "Введите плотность воздуха (кг/м³): ";
            cin >> rho;
            cout << "Введите скорость (м/с): ";
            cin >> V;
            cout << "Введите площадь крыла (м²): ";
            cin >> S;
            cout << "Введите коэффициент подъемной силы C_L: ";
            cin >> C_L;

            double L = 0.5 * rho * V * V * S * C_L;

            cout << "Подъемная сила L = " << L << " Н" << endl;
            break; 
        }
        case 2: {
            double rho, V, S, C_D;

            cout << "Введите плотность воздуха (кг/м³): ";
            cin >> rho;
            cout << "Введите скорость (м/с): ";
            cin >> V;
            cout << "Введите площадь (м²): ";
            cin >> S;
            cout << "Введите коэффициент сопротивления C_D: ";
            cin >> C_D;

            double D = calculateDrag(rho, V, S, C_D);

            cout << "Аэродинамическое сопротивление D = " << D << " Н" << endl;
            break; 
        }
        case 3: {
            double m, L, D, T, g = 9.81;

            cout << "Введите массу самолета (кг): ";
            cin >> m;
            cout << "Введите подъемную силу L (Н): ";
            cin >> L;
            cout << "Введите сопротивление D (Н): ";
            cin >> D;
            cout << "Введите тягу двигателя T (Н): ";
            cin >> T;

            double a_x = (T - D) / m;
            double a_y = (L - m * g) / m;

            cout << "Ускорение по направлению движения: " << a_x << " м/с²" << endl;
            cout << "Вертикальное ускорение: " << a_y << " м/с²" << endl;
            break; 
        }
        case 4: {
            double h, a_y;

            cout << "Введите высоту набора h (м): ";
            cin >> h;
            cout << "Введите вертикальное ускорение a_y (м/с²): ";
            cin >> a_y;

            if (h <= 0 || a_y <= 0) {
                cout << "Ошибка: высота и ускорение должны быть положительными." << endl;
                return 1;
            }

            double t = sqrt(2 * h / a_y);

            cout << "Время набора высоты: " << t << " с" << endl;
            break; 
        }
        case 5: {
            const int N = 3;
            Aircraft planes[N] = {
                {10000, 50, 30000, 0.3, 0.02},
                {12000, 60, 35000, 0.35, 0.025},
                {9000, 45, 28000, 0.32, 0.018}
            };

            double rho = 1.225, g = 9.81;
            double best_time = INFINITY;
            int best_index = -1;

            for (int i = 0; i < N; i++) {
                double L = 0.5 * rho * 250 * 250 * planes[i].S * planes[i].C_L;
                double D = 0.5 * rho * 250 * 250 * planes[i].S * planes[i].C_D;
                double a_y = (L - planes[i].m * g) / planes[i].m;

                if (a_y <= 0) {
                    cout << "Самолет " << i + 1 << " не набирает высоту." << endl;
                    continue;
                }

                double h = 1000; // заданная высота
                double t = sqrt(2 * h / a_y);

                cout << "Самолет " << i + 1 << ": время набора = " << t << " с" << endl;

                if (t < best_time) {
                    best_time = t;
                    best_index = i;
                }
            }

            if (best_index != -1) {
                cout << "Самолет " << best_index + 1 << " набирает высоту быстрее всех." << endl;
            }
            break; 
        }
        case 6: {
            const int N = 5;
            double V[N] = { 100, 110, 120, 130, 140 };
            double rho[N] = { 1.225, 1.2, 1.18, 1.15, 1.12 };
            double S = 50, C_L = 0.3;

            cout << setw(10) << "Шаг" << setw(15) << "Скорость"
                << setw(15) << "Плотность" << setw(20) << "Подъемная сила" << endl;

            for (int i = 0; i < N; i++) {
                double L = 0.5 * rho[i] * V[i] * V[i] * S * C_L;
                cout << setw(10) << i + 1
                    << setw(15) << V[i]
                    << setw(15) << rho[i]
                    << setw(20) << L << endl;
            }
            break; 
        }
        case 7: {
            double a;

            cout << "Введите ускорение самолета (м/с²): ";
            cin >> a;

            if (a > 0.5) {
                cout << "Режим: набор высоты" << endl;
            }
            else if (a >= 0 && a <= 0.5) {
                cout << "Режим: горизонтальный полет" << endl;
            }
            else if (a < 0) {
                cout << "Режим: снижение" << endl;
            }
            else {
                cout << "Некорректный ввод" << endl;
            }
            break; 
        }
        case 8: {
            const int N = 4;
            Aircraft planes[N] = {
                {10000, 30000, 0.3, 0.02},
                {12000, 35000, 0.35, 0.025},
                {9000, 28000, 0.32, 0.018},
                {11000, 32000, 0.33, 0.022}
            };

            double rho = 1.225, S = 50, g = 9.81, V = 250;
            double times[N];

            for (int i = 0; i < N; i++) {
                double L = 0.5 * rho * V * V * S * planes[i].C_L;
                double D = 0.5 * rho * V * V * S * planes[i].C_D;
                double a_y = (L - planes[i].m * g) / planes[i].m;

                if (a_y <= 0) {
                    times[i] = INFINITY;
                }
                else {
                    times[i] = sqrt(2 * 1000 / a_y);
                }
                cout << "Самолет " << i + 1 << ": время = " << times[i] << " с" << endl;
            }

            // Простая сортировка (пузырьком) для наглядности
            for (int i = 0; i < N - 1; i++) {
                for (int j = 0; j < N - i - 1; j++) {
                    if (times[j] > times[j + 1]) {
                        swap(times[j], times[j + 1]);
                        swap(planes[j], planes[j + 1]);
                    }
                }
            }

            cout << "\nОтсортировано по времени набора:" << endl;
            for (int i = 0; i < N; i++) {
                cout << "Самолет " << i + 1 << ": " << times[i] << " с" << endl;
            }
            break; 
        }
        case 9: {
            int N;
            cout << "Введите количество самолетов: ";
            cin >> N;

            double max_acceleration = -INFINITY;
            int best_plane = -1;

            for (int i = 0; i < N; i++) {
                double m, S, T, C_L, C_D;
                cout << "\nСамолет " << i + 1 << ":" << endl;
                cout << "Масса (кг): "; cin >> m;
                cout << "Площадь крыла (м²): "; cin >> S;
                cout << "Тяга (Н): "; cin >> T;
                cout << "C_L: "; cin >> C_L;
                cout << "C_D: "; cin >> C_D;

                double rho = 1.225, V = 250, g = 9.81;
                double L = 0.5 * rho * V * V * S * C_L;
                double D = 0.5 * rho * V * V * S * C_D;
                double a_x = (T - D) / m;

                cout << "Ускорение: " << a_x << " м/с²" << endl;

                if (a_x > max_acceleration) {
                    max_acceleration = a_x;
                    best_plane = i + 1;
                }
            }

            if (best_plane != -1) {
                cout << "\nСамолет " << best_plane << " имеет наибольшее ускорение: "
                    << max_acceleration << " м/с²" << endl;
            }
            break; 
        }
        case 10: {
            double T_min, T_max, dT, m, C_L, C_D, S, h, V;

            cout << "Введите минимальную тягу (Н): "; cin >> T_min;
            cout << "Введите максимальную тягу (Н): "; cin >> T_max;
            cout << "Введите шаг изменения тяги (Н): "; cin >> dT;
            cout << "Введите массу самолета (кг): "; cin >> m;
            cout << "Введите C_L: "; cin >> C_L;
            cout << "Введите C_D: "; cin >> C_D;
            cout << "Введите площадь крыла (м²): "; cin >> S;
            cout << "Введите высоту набора (м): "; cin >> h;
            cout << "Введите скорость (м/с): "; cin >> V;

            double rho = 1.225, g = 9.81;
            double best_T = T_min, best_time = INFINITY;

            for (double T = T_min; T <= T_max; T += dT) {
                double L = 0.5 * rho * V * V * S * C_L;
                double D = 0.5 * rho * V * V * S * C_D;
                double a_y = (L - m * g) / m;

                if (a_y <= 0) continue;

                double t = sqrt(2 * h / a_y);

                if (t < best_time) {
                    best_time = t;
                    best_T = T;
                }
            }

            if (best_time == INFINITY) {
                cout << "Невозможно набрать высоту при данных параметрах." << endl;
            }
            else {
                cout << "Оптимальная тяга: " << best_T << " Н" << endl;
                cout << "Минимальное время набора: " << best_time << " с" << endl;
            }
            break; 
        }
        default: {
            
            break; 
        }
    }
}
