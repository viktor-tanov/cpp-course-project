#pragma once
#include <string>
#include <vector>

#include "service/Clinic.h"

class ClinicRepository {
public:
    ClinicRepository();
    explicit ClinicRepository(const std::string& directory);

    const std::string& getDirectory() const;
    void setDirectory(const std::string& directory);

    Clinic load(std::vector<std::string>& warnings) const;
    void save(const Clinic& clinic) const;

private:
    std::string m_directory;
};
