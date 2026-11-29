#pragma once

#include <string>

#include "ports/DateSource.hpp"

namespace qbgotec {

class FileDate : public DateSource {
public:
    explicit FileDate(std::string path);

    Date today() const override;
    void setToday(const Date& date) const;

    const std::string& path() const { return path_; }

private:
    std::string path_;
};

}  // namespace qbgotec
