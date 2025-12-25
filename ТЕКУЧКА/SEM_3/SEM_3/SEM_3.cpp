#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iomanip>

struct Point {
    double x, y, z;
};

class Rocket {
private:
    double x, y, z;
    double vx, vy, vz;
public:
    Rocket(double vx0, double vy0, double vz0)
        : x(0), y(0), z(0), vx(vx0), vy(vy0), vz(vz0) {}

    void updatePosition(double dt) {
        x += vx * dt;
        y += vy * dt;
        z += vz * dt;
    }

    void printPosition() const {
        std::cout << std::fixed << std::setprecision(2)
            << "(" << x << ", " << y << ", " << z << ")";
    }
};


int main()
{
    int tusk_num = 1;
    switch (tusk_num) {
    case 1: {
        double v0 = 50.0;
        double g = 9.8;
        double dt = 1.0;

        std::vector<double> times;
        std::vector<double> heights;

        // Резервируем память для оптимизации
        times.reserve(static_cast<int>(v0 * 2 / g / dt) + 10);

        for (double t = 0.0; t <= 1000; t += dt) {
            double h = v0 * t - 0.5 * g * t * t;
            if (h < 0) break;
            times.push_back(t);
            heights.push_back(h);
        }

        // Заголовок таблицы
        std::cout << std::setw(10) << "t (c)" << std::setw(15) << "h (м)" << std::endl;
        std::cout << std::string(25, '-') << std::endl;

        // Данные
        for (size_t i = 0; i < times.size(); ++i) {
            std::cout << std::fixed << std::setprecision(2)
                << std::setw(10) << times[i]
                << std::setw(15) << heights[i] << std::endl;
        }
        break;
    }
    case 2: {
        // Допустим, heights уже заполнен из задачи 1
        std::vector<double> heights = { /* данные */ };
        std::vector<double> times = { /* данные */ };

        if (heights.empty()) {
            std::cout << "Данные отсутствуют." << std::endl;
            return 0;
        }

        // Используем STL
        auto max_it = std::max_element(heights.begin(), heights.end());
        size_t idx = std::distance(heights.begin(), max_it);

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Максимальная высота: " << *max_it << " м" << std::endl;
        std::cout << "Время достижения: " << times[idx] << " с" << std::endl;
        break;
    }
    case 3: {
        double v0 = 50.0;
        double g = 9.8;
        double dt = 1.0;
        double t_max = v0 / g * 2; // Примерно до падения

        std::vector<double> times;
        std::vector<double> velocities;

        for (double t = 0.0; t <= t_max; t += dt) {
            double v = v0 - g * t;
            times.push_back(t);
            velocities.push_back(v);
        }

        std::cout << std::setw(10) << "t (c)" << std::setw(15) << "v (м/с)" << std::endl;
        std::cout << std::string(25, '-') << std::endl;

        for (size_t i = 0; i < times.size(); ++i) {
            std::cout << std::fixed << std::setprecision(2)
                << std::setw(10) << times[i]
                << std::setw(15) << velocities[i] << std::endl;
        }
        break;
    }
    case 4: {
        std::vector<double> velocities = { /* данные из задачи 3 */ };

        if (velocities.empty()) {
            std::cout << "Вектор скоростей пуст." << std::endl;
            return 0;
        }

        double sum = std::accumulate(velocities.begin(), velocities.end(), 0.0);
        double avg = sum / velocities.size();

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Средняя скорость: " << avg << " м/с" << std::endl;
        break;
    }
    case 5: {
        double vx = 30.0, vy = 20.0, vz = 40.0;
        double dt = 0.1;
        double t_max = 10.0;

        std::vector<Point> traj;
        traj.reserve(static_cast<int>(t_max / dt) + 10);

        double x = 0, y = 0, z = 0;

        for (double t = 0; t <= t_max; t += dt) {
            x += vx * dt;
            y += vy * dt;
            z += vz * dt;
            traj.push_back({ x, y, z });
        }

        std::cout << std::setw(10) << "t (c)"
            << std::setw(15) << "x (м)"
            << std::setw(15) << "y (м)"
            << std::setw(15) << "z (м)" << std::endl;
        std::cout << std::string(55, '-') << std::endl;

        for (size_t i = 0; i < traj.size(); ++i) {
            std::cout << std::fixed << std::setprecision(2)
                << std::setw(10) << i * dt
                << std::setw(15) << traj[i].x
                << std::setw(15) << traj[i].y
                << std::setw(15) << traj[i].z << std::endl;
        }
        break;
    }
    case 6: {
        std::vector<double> heights = { 15.0, 5.0, 20.0, 8.0, 30.0, 3.0 };

        auto new_end = std::remove_if(heights.begin(), heights.end(),
            [](double h) { return h < 10.0; });
        heights.erase(new_end, heights.end());

        std::cout << "Оставшиеся высоты (>= 10 м): ";
        for (double h : heights) std::cout << h << " ";
        std::cout << std::endl;

        break;
    }
    case 7: {
        std::vector<double> heights = { 50, 40, 30, 20, 10, 0, -5, -10 };
        std::vector<double> times = { 0, 1, 2, 3, 4, 5, 6, 7 };

        auto it = std::find_if(heights.begin(), heights.end(),
            [](double h) { return h <= 0.0; });

        if (it == heights.end()) {
            std::cout << "Падения не было в диапазоне." << std::endl;
        }
        else {
            size_t idx = std::distance(heights.begin(), it);
            std::cout << "Падение на шаге " << idx
                << ", время = " << times[idx]
                << " с, высота = " << *it << " м" << std::endl;
        }
        break;
    }
    case 8: {
        std::vector<double> heights1 = { 0, 20, 40, 60, 40, 20, 0 };
        std::vector<double> times1 = { 0, 1, 2, 3, 4, 5, 6 };

        std::vector<double> heights2 = { 0, 30, 50, 70, 50, 30, 10 };
        std::vector<double> times2 = { 0, 1, 2, 3, 4, 5, 6 };

        auto max1_it = std::max_element(heights1.begin(), heights1.end());
        auto max2_it = std::max_element(heights2.begin(), heights2.end());

        size_t idx1 = std::distance(heights1.begin(), max1_it);
        size_t idx2 = std::distance(heights2.begin(), max2_it);

        std::cout << "Ракета 1: max = " << *max1_it << " м в t = " << times1[idx1] << " с" << std::endl;
        std::cout << "Ракета 2: max = " << *max2_it << " м в t = " << times2[idx2] << " с" << std::endl;

        if (*max1_it > *max2_it)
            std::cout << "Ракета 1 выше." << std::endl;
        else if (*max1_it < *max2_it)
            std::cout << "Ракета 2 выше." << std::endl;
        else
            std::cout << "Высоты равны." << std::endl;
        break;
    }
    case 9: {
        std::vector<double> h = { 10.0, 12.0, 11.5, 13.0, 12.5, 11.0, 10.5 };
        std::vector<double> smoothed(h.size());

        int n = h.size();
        for (int i = 0; i < n; ++i) {
            if (i == 0 || i == n - 1) {
                smoothed[i] = h[i];
            }
            else {
                smoothed[i] = (h[i - 1] + h[i] + h[i + 1]) / 3.0;
            }
        }

        std::cout << std::setw(10) << "Исходная" << std::setw(15) << "Сглаженная" << std::endl;
        for (size_t i = 0; i < h.size(); ++i) {
            std::cout << std::fixed << std::setprecision(2)
                << std::setw(10) << h[i]
                << std::setw(15) << smoothed[i] << std::endl;
        }
        break;
    }
    case 10: {
        std::vector<Rocket> squad;
        squad.reserve(5);

        squad.emplace_back(100, 10, 0);
        squad.emplace_back(90, 15, -5);
        squad.emplace_back(110, 5, 10);
        squad.emplace_back(95, 20, -10);
        squad.emplace_back(105, 0, 5);

        double dt = 0.1;
        double T = 10.0;

        for (double t = 0; t <= T; t += dt) {
            for (auto& rocket : squad) {
                rocket.updatePosition(dt);
            }
        }

        std::cout << "Конечные положения ракет:" << std::endl;
        for (size_t i = 0; i < squad.size(); ++i) {
            std::cout << "Ракета " << i + 1 << ": ";
            squad[i].printPosition();
            std::cout << std::endl;
        }
        break;
    }
    case 11: {
        std::vector<double> heights = { 0, 50, 100, 80, 60, 40, 20, 0 };
        std::vector<double> times = { 0, 1, 2, 3, 4, 5, 6, 7 };

        auto max_it = std::max_element(heights.begin(), heights.end());
        size_t idx = std::distance(heights.begin(), max_it);

        std::cout << "Максимальная высота: " << *max_it
            << " м в момент t = " << times[idx] << " с" << std::endl;
        break;
    }
    case 12: {
        std::vector<double> sensor_data = { 0.1, 0.0, 2.3, 0.0, 4.5, 0.0, 6.7 };

        int zero_count = std::count(sensor_data.begin(), sensor_data.end(), 0.0);

        std::cout << "Количество нулевых показаний: " << zero_count << std::endl;
        break;
    }
    case 13: {
        std::vector<double> temperatures = { 50, -150, 100, 250, 30, 300, -50, 80 };

        auto new_end = std::remove_if(temperatures.begin(), temperatures.end(),
            [](double temp) { return temp < -100 || temp > 200; });
        temperatures.erase(new_end, temperatures.end());

        std::cout << "Очищенные данные: ";
        for (double t : temperatures) std::cout << t << " ";
        std::cout << std::endl;

        break;
    }
    case 14: {
        std::vector<double> y_coords = { 0, 10, 25, 45, 70, 100 };
        std::vector<double> displacements(y_coords.size());

        // Разности соседних координат
        std::adjacent_difference(y_coords.begin(), y_coords.end(), displacements.begin());

        // Суммируем абсолютные значения (игнорируем первый элемент, т.к. он = y_coords[0])
        double total_path = std::accumulate(displacements.begin() + 1, displacements.end(), 0.0,
            [](double sum, double d) { return sum + std::abs(d); });

        std::cout << "Суммарный путь: " << total_path << " м" << std::endl;

        break;
    }
    case 15: {
        std::vector<double> x_coords = { 30, 10, 20, 10, 30, 40, 20 };

        // Сортировка
        std::sort(x_coords.begin(), x_coords.end());

        // Удаление дубликатов
        auto last = std::unique(x_coords.begin(), x_coords.end());
        x_coords.erase(last, x_coords.end());

        std::cout << "Уникальные отсортированные координаты X: ";
        for (double x : x_coords) std::cout << x << " ";
        std::cout << std::endl;
        break;
    }
    default: {

        break;
    }
    }
}