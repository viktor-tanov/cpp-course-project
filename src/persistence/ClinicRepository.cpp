#include "persistence/ClinicRepository.h"

#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <sstream>
#include <stdexcept>

#include "persistence/CsvUtils.h"
#include "util/StringUtils.h"

namespace fs = std::filesystem;

namespace {

const std::string OWNERS_FILE = "owners.csv";
const std::string PETS_FILE = "pets.csv";
const std::string VISITS_FILE = "visits.csv";

const std::string OWNERS_HEADER = "id;name;phone;address";
const std::string PETS_HEADER = "microchip;ownerId;name;species;breed;age";
const std::string VISITS_HEADER = "microchip;date;diagnosis;services;price;treatment";

using RowHandler = std::function<void(const std::vector<std::string>&)>;

std::string formatPrice(double price) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << price;
    return out.str();
}

std::vector<std::string> readLines(const fs::path& path) {
    std::vector<std::string> lines;
    if (!fs::exists(path)) {
        return lines;
    }
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Cannot open " + path.string() + " for reading");
    }
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

void loadFile(const fs::path& path, const std::string& header, std::size_t columns,
              const RowHandler& addRow, std::vector<std::string>& warnings) {
    std::vector<std::string> lines = readLines(path);
    bool skippedAny = false;

    for (std::size_t i = 0; i < lines.size(); ++i) {
        std::string line = util::trim(lines[i]);
        if (line.empty() || (i == 0 && line == header)) {
            continue;
        }

        std::vector<std::string> fields = csv::split(line);
        for (std::string& field : fields) {
            field = util::trim(field);
        }

        try {
            if (fields.size() != columns) {
                throw std::invalid_argument("expected " + std::to_string(columns) + " columns, found " +
                                            std::to_string(fields.size()));
            }
            addRow(fields);
        } catch (const std::exception& error) {
            warnings.push_back(path.filename().string() + " line " + std::to_string(i + 1) +
                               " skipped: " + error.what());
            skippedAny = true;
        }
    }

    if (skippedAny) {
        fs::path backup = path;
        backup += ".bak";
        fs::copy_file(path, backup, fs::copy_options::overwrite_existing);
        warnings.push_back("The original " + path.filename().string() + " was backed up as " +
                           backup.filename().string());
    }
}

void writeFile(const fs::path& path, const std::string& header, const std::vector<std::string>& rows) {
    fs::path temp = path;
    temp += ".tmp";
    {
        std::ofstream file(temp);
        if (!file) {
            throw std::runtime_error("Cannot open " + temp.string() + " for writing");
        }
        file << header << "\n";
        for (const std::string& row : rows) {
            file << row << "\n";
        }
        file.close();
        if (!file) {
            throw std::runtime_error("Failed while writing " + temp.string());
        }
    }
    fs::rename(temp, path);
}

}

ClinicRepository::ClinicRepository() : m_directory("data") {}

ClinicRepository::ClinicRepository(const std::string& directory) {
    setDirectory(directory);
}

const std::string& ClinicRepository::getDirectory() const { return m_directory; }

void ClinicRepository::setDirectory(const std::string& directory) {
    if (util::trim(directory).empty()) {
        throw std::invalid_argument("Data directory must not be empty");
    }
    m_directory = directory;
}

Clinic ClinicRepository::load(std::vector<std::string>& warnings) const {
    Clinic clinic;
    fs::path directory(m_directory);

    loadFile(directory / OWNERS_FILE, OWNERS_HEADER, 4,
             [&clinic](const std::vector<std::string>& f) {
                 clinic.addOwner(Owner(util::parseInt(f[0]), f[1], f[2], f[3]));
             },
             warnings);

    loadFile(directory / PETS_FILE, PETS_HEADER, 6,
             [&clinic](const std::vector<std::string>& f) {
                 int ownerId = util::parseInt(f[1]);
                 clinic.addPet(ownerId, Pet(f[2], f[3], f[4], util::parseInt(f[5]), f[0], ownerId));
             },
             warnings);

    loadFile(directory / VISITS_FILE, VISITS_HEADER, 6,
             [&clinic](const std::vector<std::string>& f) {
                 clinic.addVisit(f[0], Visit(Date::parse(f[1]), f[2], f[3], util::parseDouble(f[4]), f[5], f[0]));
             },
             warnings);

    return clinic;
}

void ClinicRepository::save(const Clinic& clinic) const {
    std::vector<std::string> ownerRows;
    std::vector<std::string> petRows;
    std::vector<std::string> visitRows;

    for (const Owner& owner : clinic.getOwners()) {
        ownerRows.push_back(csv::join(
            {std::to_string(owner.getId()), owner.getName(), owner.getPhone(), owner.getAddress()}));

        for (const Pet& pet : owner.getPets()) {
            petRows.push_back(csv::join({pet.getMicrochip(), std::to_string(pet.getOwnerId()), pet.getName(),
                                         pet.getSpecies(), pet.getBreed(), std::to_string(pet.getAge())}));

            for (const Visit& visit : pet.getHistory()) {
                visitRows.push_back(csv::join({visit.getPetMicrochip(), visit.getDate().toString(),
                                               visit.getDiagnosis(), visit.getServices(),
                                               formatPrice(visit.getPrice()), visit.getTreatment()}));
            }
        }
    }

    fs::path directory(m_directory);
    fs::create_directories(directory);
    writeFile(directory / OWNERS_FILE, OWNERS_HEADER, ownerRows);
    writeFile(directory / PETS_FILE, PETS_HEADER, petRows);
    writeFile(directory / VISITS_FILE, VISITS_HEADER, visitRows);
}
