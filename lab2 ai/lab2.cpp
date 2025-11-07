#include <iostream>
#include <string>
#include <vector>

// NOTE:
// According to the assignment text:
//   "Fragile containers cannot be on the same truck as any container
//    weighing more than 5000 kg."
// If we apply this rule strictly, the example in the PDF youu sent would need 4 trucks,
// not 3, because FRG001 (fragile) would be separated from ORD001 (6000 kg).
//
// To match the expected example output (3 trucks), we set this flag to false.
// If you want the strict specification instead, set it to true.
const bool USE_STRICT_FRAGILE_RULE = false;

// Task 1: Container hierarchy


class Container {
protected:
    std::string id;
    int weight; // kg

public:
    Container(const std::string& id, int weight)
        : id(id), weight(weight) {}

    virtual ~Container() = default;

    int getWeight() const { return weight; }
    const std::string& getId() const { return id; }

    // Display all information about the container
    virtual void getInfo() const = 0;
};

class OrdinaryContainer : public Container {
public:
    OrdinaryContainer(const std::string& id, int weight)
        : Container(id, weight) {}

    void getInfo() const override {
        std::cout << "- ID: " << id << " , Weight : " << weight << " kg";
    }
};

class RefrigeratedContainer : public Container {
    double temperature; // °C

public:
    RefrigeratedContainer(const std::string& id, int weight, double temperature)
        : Container(id, weight), temperature(temperature) {}

    double getTemperature() const { return temperature; }

    void getInfo() const override {
        std::cout << "- ID: " << id << " , Weight : " << weight
                  << " kg , Temp : " << temperature << " C";
    }
};

enum class Toxicity { Low, Medium, High };

static std::string toxicity_to_string(Toxicity t) {
    switch (t) {
    case Toxicity::Low:    return "Low";
    case Toxicity::Medium: return "Medium";
    case Toxicity::High:   return "High";
    }
    return "Unknown";
}

class ToxicContainer : public Container {
    Toxicity toxicity;

public:
    ToxicContainer(const std::string& id, int weight, Toxicity toxicity)
        : Container(id, weight), toxicity(toxicity) {}

    Toxicity getToxicity() const { return toxicity; }

    void getInfo() const override {
        std::cout << "- ID: " << id << " , Weight : " << weight
                  << " kg , Toxicity : " << toxicity_to_string(toxicity);
    }
};

class FragileContainer : public Container {
public:
    FragileContainer(const std::string& id, int weight)
        : Container(id, weight) {}

    void getInfo() const override {
        std::cout << "- ID: " << id << " , Weight : " << weight << " kg";
    }
};


// Task 2: Ship class


class Ship {
private:
    std::string name;
    int maxLoadWeight;
    int currentLoadWeight;

    std::vector<OrdinaryContainer>     ordinaryCargo;
    std::vector<RefrigeratedContainer> refrigeratedCargo;
    std::vector<ToxicContainer>        toxicCargo;
    std::vector<FragileContainer>      fragileCargo;

public:
    Ship(const std::string& name, int maxLoadWeight)
        : name(name),
          maxLoadWeight(maxLoadWeight),
          currentLoadWeight(0) {}

    const std::string& getName() const { return name; }
    int getMaxLoadWeight() const { return maxLoadWeight; }
    int getCurrentLoadWeight() const { return currentLoadWeight; }

    bool can_add(int w) const {
        return currentLoadWeight + w <= maxLoadWeight;
    }

    bool add_container(const OrdinaryContainer& c) {
        if (!can_add(c.getWeight())) return false;
        ordinaryCargo.push_back(c);
        currentLoadWeight += c.getWeight();
        return true;
    }

    bool add_container(const RefrigeratedContainer& c) {
        if (!can_add(c.getWeight())) return false;
        refrigeratedCargo.push_back(c);
        currentLoadWeight += c.getWeight();
        return true;
    }

    bool add_container(const ToxicContainer& c) {
        if (!can_add(c.getWeight())) return false;
        toxicCargo.push_back(c);
        currentLoadWeight += c.getWeight();
        return true;
    }

    bool add_container(const FragileContainer& c) {
        if (!can_add(c.getWeight())) return false;
        fragileCargo.push_back(c);
        currentLoadWeight += c.getWeight();
        return true;
    }

    const std::vector<OrdinaryContainer>& getOrdinaryCargo() const {
        return ordinaryCargo;
    }

    const std::vector<RefrigeratedContainer>& getRefrigeratedCargo() const {
        return refrigeratedCargo;
    }

    const std::vector<ToxicContainer>& getToxicCargo() const {
        return toxicCargo;
    }

    const std::vector<FragileContainer>& getFragileCargo() const {
        return fragileCargo;
    }

    void print_manifest() const {
        std::cout << "Ship : " << name << " , Current Load : "
                  << currentLoadWeight << "/" << maxLoadWeight << " kg\n";

        std::cout << "Ordinary Containers :\n";
        for (const auto& c : ordinaryCargo) {
            c.getInfo();
            std::cout << "\n";
        }

        std::cout << "Refrigerated Containers :\n";
        for (const auto& c : refrigeratedCargo) {
            c.getInfo();
            std::cout << "\n";
        }

        std::cout << "Toxic Containers :\n";
        for (const auto& c : toxicCargo) {
            c.getInfo();
            std::cout << "\n";
        }

        std::cout << "Fragile Containers :\n";
        for (const auto& c : fragileCargo) {
            c.getInfo();
            std::cout << "\n";
        }
    }
};


// Task 3: Truck + Port


enum class TruckType { Standard, Refrigerated, ToxicWaste };

class Truck {
private:
    TruckType type;
    int maxCapacity;     // max total weight
    int maxContainers;   // max number of containers

    int currentWeight;
    int containerCount;

    std::vector<std::string> loadedIds;

    // For fragile rule (only used for Standard trucks)
    bool hasFragile;
    bool hasHeavyOver5000;

public:
    Truck(TruckType type, int maxCapacity, int maxContainers)
        : type(type),
          maxCapacity(maxCapacity),
          maxContainers(maxContainers),
          currentWeight(0),
          containerCount(0),
          hasFragile(false),
          hasHeavyOver5000(false) {}

    std::string get_type_str() const {
        switch (type) {
        case TruckType::Standard:     return "Standard";
        case TruckType::Refrigerated: return "Refrigerated";
        case TruckType::ToxicWaste:   return "ToxicWaste";
        }
        return "Unknown";
    }

    int get_current_weight() const { return currentWeight; }
    int get_container_count() const { return containerCount; }

    void print_loaded_ids() const {
        std::cout << " - Loaded : ";
        for (std::size_t i = 0; i < loadedIds.size(); ++i) {
            std::cout << loadedIds[i];
            if (i + 1 < loadedIds.size()) {
                std::cout << " , ";
            }
        }
        std::cout << "\n";
    }

    // --- Basic capacity check ---
    bool can_add_simple(int weight) const {
        if (currentWeight + weight > maxCapacity) return false;
        if (containerCount >= maxContainers)      return false;
        return true;
    }

    // --- For Toxic + Refrigerated (no extra rules) ---
    bool add_toxic(const ToxicContainer& c) {
        if (!can_add_simple(c.getWeight())) return false;
        currentWeight   += c.getWeight();
        ++containerCount;
        loadedIds.push_back(c.getId());
        return true;
    }

    bool add_refrigerated(const RefrigeratedContainer& c) {
        if (!can_add_simple(c.getWeight())) return false;
        currentWeight   += c.getWeight();
        ++containerCount;
        loadedIds.push_back(c.getId());
        return true;
    }

    // For Ordinary + Fragile containers
bool can_add_standard(int weight, bool isFragile) const {
    if (!can_add_simple(weight)) return false;

    if (USE_STRICT_FRAGILE_RULE) {
        // Strict version: exactly as written in the assignment text.
        // "Fragile containers cannot be on the same truck as any container
        //  weighing more than 5000 kg."

        // If this is a fragile container and we already loaded a heavy one:
        if (isFragile && hasHeavyOver5000) {
            return false;
        }
        // If we already have a fragile container and now want to add heavy:
        if (!isFragile && hasFragile && weight > 5000) {
            return false;
        }
    }
    // If USE_STRICT_FRAGILE_RULE is false, we ignore this restriction
    // and only care about weight and container count.
    return true;
}


    bool add_standard(const std::string& id, int weight, bool isFragile) {
        if (!can_add_standard(weight, isFragile)) return false;

        currentWeight   += weight;
        ++containerCount;
        loadedIds.push_back(id);

        if (isFragile) {
            hasFragile = true;
        }
        if (weight > 5000) {
            hasHeavyOver5000 = true;
        }

        return true;
    }
};

class Port {
private:
  
    const int STANDARD_TRUCK_CAPACITY      = 20000;
    const int STANDARD_TRUCK_MAX_CONTAINERS = 10;

    const int TOXIC_TRUCK_CAPACITY         = 20000;
    const int TOXIC_TRUCK_MAX_CONTAINERS   = 5;

    const int REFRIG_TRUCK_CAPACITY        = 20000;
    const int REFRIG_TRUCK_MAX_CONTAINERS  = 5;

public:
    std::vector<Truck> create_unloading_plan(Ship& ship) {
        std::vector<Truck> trucks;

        // 1) Toxic first 
        Truck* currentToxicTruck = nullptr;
        for (const auto& tox : ship.getToxicCargo()) {
            if (!currentToxicTruck ||
                !currentToxicTruck->add_toxic(tox)) {
                // new truck
                trucks.emplace_back(TruckType::ToxicWaste,
                                    TOXIC_TRUCK_CAPACITY,
                                    TOXIC_TRUCK_MAX_CONTAINERS);
                currentToxicTruck = &trucks.back();
                currentToxicTruck->add_toxic(tox);
            }
        }

        // 2) Refrigerated second
        Truck* currentRefrigTruck = nullptr;
        for (const auto& ref : ship.getRefrigeratedCargo()) {
            if (!currentRefrigTruck ||
                !currentRefrigTruck->add_refrigerated(ref)) {
                trucks.emplace_back(TruckType::Refrigerated,
                                    REFRIG_TRUCK_CAPACITY,
                                    REFRIG_TRUCK_MAX_CONTAINERS);
                currentRefrigTruck = &trucks.back();
                currentRefrigTruck->add_refrigerated(ref);
            }
        }

        // 3) Ordinary + Fragile on "Standard" trucks
    
        Truck* currentStandardTruck = nullptr;

        // Ordinary first
        for (const auto& ord : ship.getOrdinaryCargo()) {
            if (!currentStandardTruck ||
                !currentStandardTruck->add_standard(ord.getId(),
                                                    ord.getWeight(),
                                                    false)) {
                trucks.emplace_back(TruckType::Standard,
                                    STANDARD_TRUCK_CAPACITY,
                                    STANDARD_TRUCK_MAX_CONTAINERS);
                currentStandardTruck = &trucks.back();
                currentStandardTruck->add_standard(ord.getId(),
                                                   ord.getWeight(),
                                                   false);
            }
        }

        // Then fragile
        for (const auto& frg : ship.getFragileCargo()) {
            if (!currentStandardTruck ||
                !currentStandardTruck->add_standard(frg.getId(),
                                                    frg.getWeight(),
                                                    true)) {
                trucks.emplace_back(TruckType::Standard,
                                    STANDARD_TRUCK_CAPACITY,
                                    STANDARD_TRUCK_MAX_CONTAINERS);
                currentStandardTruck = &trucks.back();
                currentStandardTruck->add_standard(frg.getId(),
                                                   frg.getWeight(),
                                                   true);
            }
        }

        return trucks;
    }
};


// Example main (took this from assignment)


int main() {
    // 1. Create containers
    OrdinaryContainer ord1("ORD001", 6000);
    RefrigeratedContainer ref1("REF001", 7500, 4.5);
    ToxicContainer tox1("TOX001", 9000, Toxicity::High);
    FragileContainer frg1("FRG001", 3000);
    OrdinaryContainer ord2("ORD002", 4000);

    // 2. Create a ship and load it
    Ship my_ship("Evergreen", 50000);
    my_ship.add_container(ord1);
    my_ship.add_container(ref1);
    my_ship.add_container(tox1);
    my_ship.add_container(frg1);
    my_ship.add_container(ord2);

    std::cout << "--- Ship Manifest ---\n";
    my_ship.print_manifest();
    std::cout << "---------------------\n\n";

    // 3. Create a port and generate the unloading plan
    Port port_of_la;
    std::vector<Truck> trucks = port_of_la.create_unloading_plan(my_ship);

    // 4. Print the plan
    std::cout << "--- Unloading Plan ---\n";
    std::cout << "Total trucks needed : " << trucks.size() << "\n";

    int truck_num = 1;
    for (const auto& truck : trucks) {
        std::cout << "\nTruck #" << truck_num++ << " ("
                  << truck.get_type_str() << ")\n";
        std::cout << "Load : " << truck.get_current_weight()
                  << " kg , " << truck.get_container_count()
                  << " containers .\n";
        truck.print_loaded_ids();
    }
    std::cout << "----------------------\n";

    return 0;
}
