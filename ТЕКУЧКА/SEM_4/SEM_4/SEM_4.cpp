#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iomanip>

class Sensor {
private:
    double signalStrength; // в дБ
    bool isActive;
public:
    Sensor(double strength) : signalStrength(strength), isActive(true) {
        if (signalStrength < 0) signalStrength = 0;
    }

    void activate() { isActive = true; }
    void deactivate() { isActive = false; }

    void setSignalStrength(double s) {
        if (s < 0) s = 0;
        signalStrength = s;
    }

    double getSignalStrength() const { return signalStrength; }

    void printStatus() const {
        std::cout << "Датчик " << (isActive ? "активен" : "выключен")
            << " | Сила сигнала: " << std::fixed << std::setprecision(1)
            << signalStrength << " дБ" << std::endl;
    }
};

class Trajectory {
private:
    double startX, startY;
    double angle; // в градусах
public:
    Trajectory() : startX(0), startY(0), angle(0) {}
    Trajectory(double x, double y, double ang) : startX(x), startY(y), angle(ang) {}

    void printTrajectory() const {
        std::cout << "Старт: (" << startX << ", " << startY
            << "), угол: " << angle << "°" << std::endl;
    }
};

class Engine {
private:
    double thrust;    // Н
    double fuelFlow;  // кг/с
    double fuel;      // кг
public:
    Engine(double T, double F) : thrust(T), fuelFlow(F) {}
    Engine(double t, double ff, double f) : thrust(t), fuelFlow(ff), fuel(f) {}

    double getSpecificImpulse() const {
        if (fuelFlow == 0) return 0;
        return thrust / (fuelFlow * 9.81);
    }

    void printInfo() const {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Тяга: " << thrust << " Н | Расход: " << fuelFlow
            << " кг/с | Удельный импульс: " << getSpecificImpulse() << " с" << std::endl;
    }
    double getThrust() const { return thrust; }
    bool hasFuel() const { return fuel > 0; }

    void burn(double dt) {
        if (fuel <= 0) return;
        double consumed = fuelFlow * dt;
        if (consumed > fuel) consumed = fuel;
        fuel -= consumed;
    }
};

class Navigation {
private:
    double altitude;      // м
    double velocity;      // м/с
    double acceleration;  // м/с²
    double mass;          // кг
public:
    Navigation(double h, double v, double m) : altitude(h), velocity(v), mass(m), acceleration(0) {}

    void update(double thrust, double dt) {
        acceleration = thrust / mass - 9.81;
        velocity += acceleration * dt;
        altitude += velocity * dt;
        if (altitude < 0) altitude = 0;
    }

    void printStatus(double time) const {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "t=" << time << "c | h=" << altitude << "м | v="
            << velocity << "м/с | a=" << acceleration << "м/с²" << std::endl;
    }
};

class Gyroscope {
private:
    double angularVelocity; // °/с
    bool calibrationRequired;
public:
    Gyroscope(double av, bool cr) : angularVelocity(av), calibrationRequired(cr) {}

    void calibrate() { calibrationRequired = false; }

    void printStatus() const {
        std::cout << "Скорость: " << angularVelocity << " °/с | Калибровка "
            << (calibrationRequired ? "требуется" : "не требуется") << std::endl;
    }
};

class Autopilot {
private:
    double courseAngle; // градусы
    double altitude;    // метры
public:
    Autopilot(double course, double alt) : courseAngle(course), altitude(alt) {}

    void changeCourse(double delta) { courseAngle += delta; }
    void changeAltitude(double delta) { altitude += delta; }

    void printStatus() const {
        std::cout << "Курс: " << courseAngle << "°, высота: " << altitude << " м" << std::endl;
    }
};

class RocketStage {
private:
    double thrust;   // Н
    double burnTime; // с
    double mass;     // кг
public:
    RocketStage(double T, double t, double m) : thrust(T), burnTime(t), mass(m) {}

    double getDeltaV() const {
        if (mass == 0) return 0;
        return (thrust * burnTime) / mass;
    }

    void printInfo() const {
        std::cout << "Тяга: " << thrust << " Н, время: " << burnTime
            << " с, масса: " << mass << " кг, ΔV: " << getDeltaV() << " м/с" << std::endl;
    }
};

class FlightComputer {
private:
    double altitude; // м
    double velocity; // м/с
    double fuel;     // кг
    double thrust;   // Н
public:
    FlightComputer(double h, double v, double f, double t)
        : altitude(h), velocity(v), fuel(f), thrust(t) {}

    void simulateStep(double dt) {
        if (fuel <= 0) return;
        velocity += (thrust / 1000 - 9.8) * dt;
        altitude += velocity * dt;
        fuel -= dt * 2;
        if (fuel < 0) fuel = 0;
    }

    void printStatus() const {
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "Высота: " << altitude << " м, скорость: " << velocity
            << " м/с, топливо: " << fuel << " кг" << std::endl;
    }
};

class NavigationSystem {
private:
    double x, y;
    double velocityX, velocityY;
    bool gpsAvailable;
public:
    NavigationSystem(double x0, double y0, double vx, double vy, bool gps)
        : x(x0), y(y0), velocityX(vx), velocityY(vy), gpsAvailable(gps) {}

    void integratePosition(double dt) {
        x += velocityX * dt;
        y += velocityY * dt;
    }

    void correctGPS(double realX, double realY) {
        if (gpsAvailable) {
            x = (x + realX) / 2.0;
            y = (y + realY) / 2.0;
        }
    }

    void printPosition() const {
        std::cout << "Скорректированные координаты: (" << x << ", " << y << ")" << std::endl;
    }
};

class AutonomousControl {
private:
    double altitude;       // м
    double thrust;         // Н
    double targetAltitude; // м
public:
    AutonomousControl(double alt, double t, double target)
        : altitude(alt), thrust(t), targetAltitude(target) {}

    void updateControl() {
        if (altitude < targetAltitude) {
            thrust += 100; // увеличиваем тягу
        }
        else {
            thrust -= 100; // уменьшаем тягу
        }
        if (thrust < 0) thrust = 0;
    }

    void simulateStep(double dt) {
        altitude += (thrust / 500) * dt;
    }

    void printStatus() const {
        std::cout << "Высота: " << altitude << " м, тяга: " << thrust << " Н" << std::endl;
    }
};

class AutonomousFlightSystem {
private:
    Engine engine;
    Navigation nav;
    double time;
public:
    AutonomousFlightSystem(const Engine& e, const Navigation& n)
        : engine(e), nav(n), time(0) {}

    void simulate(double dt, double totalTime) {
        while (time < totalTime && engine.hasFuel()) {
            engine.burn(dt);
            nav.update(engine.getThrust(), dt);
            nav.printStatus(time);
            time += dt;
        }
        std::cout << "--- Полёт завершён ---" << std::endl;
    }
};

class DroneFlight {
private:
    std::vector<double> x, y;
    double totalDistance;
public:
    DroneFlight() : totalDistance(0) {
        x.push_back(0);
        y.push_back(0);
    }

    void addPoint(double newX, double newY) {
        double dx = newX - x.back();
        double dy = newY - y.back();
        totalDistance += sqrt(dx * dx + dy * dy);
        x.push_back(newX);
        y.push_back(newY);
    }

    double getTotalDistance() const { return totalDistance; }

    void printPath() const {
        std::cout << "Точки маршрута:" << std::endl;
        for (size_t i = 0; i < x.size(); ++i) {
            std::cout << "(" << x[i] << ", " << y[i] << ")" << std::endl;
        }
    }
};

int main()
{
    int tusk_num = 1;
    switch (tusk_num) {
    case 1: {
        Sensor s1(45.5);
        s1.printStatus();

        s1.setSignalStrength(-10);
        s1.printStatus();

        s1.deactivate();
        s1.printStatus();
        break;
    }
    case 2: {
        Trajectory t1;
        Trajectory t2(100, 200, 45);

        t1.printTrajectory();
        t2.printTrajectory();
        break;
    }
    case 3: {
        Engine e1(5000, 2.5);
        e1.printInfo();
        break;
    }
    case 4: {
        Gyroscope g1(120.5, true);
        g1.printStatus();

        g1.calibrate();
        g1.printStatus();

        break;
    }
    case 5: {
        Autopilot a1(90, 1000);
        a1.changeCourse(10);
        a1.changeAltitude(500);
        a1.printStatus();
        break;
    }
    case 6: {
        RocketStage s1(5000, 10, 1000);
        RocketStage s2(7000, 8, 900);
        RocketStage s3(9000, 6, 800);

        double totalV = s1.getDeltaV() + s2.getDeltaV() + s3.getDeltaV();
        std::cout << "Итоговая скорость ракеты: " << totalV << " м/с" << std::endl;

        break;
    }
    case 7: {
        FlightComputer fc(0, 0, 100, 12000);
        for (int i = 0; i < 5; i++) {
            fc.simulateStep(0.5);
            fc.printStatus();
        }
        break;
    }
    case 8: {
        NavigationSystem nav(0, 0, 100, 50, true);
        nav.integratePosition(1.0);
        nav.correctGPS(10, 60);
        nav.printPosition();
        break;
    }
    case 9: {
        AutonomousControl ac(0, 2000, 5000);
        for (int i = 0; i < 5; ++i) {
            ac.updateControl();
            ac.simulateStep(1.0);
            ac.printStatus();
        }
        break;
    }
    case 10: {
        DroneFlight d;
        d.addPoint(0, 0);
        d.addPoint(3, 4);
        d.addPoint(6, 8);

        d.printPath();
        std::cout << "Пройдено: " << std::fixed << std::setprecision(1)
            << d.getTotalDistance() << " м" << std::endl;
        break;
    }
    case 11: {
        Engine eng(15000, 5, 50);      // тяга 15000 Н, расход 5 кг/с, топливо 50 кг
        Navigation nav(0, 0, 1000);    // высота 0, скорость 0, масса 1000 кг
        AutonomousFlightSystem afs(eng, nav);

        afs.simulate(1.0, 20.0);
        break;
    }
    default: {

        break;
    }
    }
}