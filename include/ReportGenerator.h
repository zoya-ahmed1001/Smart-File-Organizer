#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include "FileInfo.h"
#include "FileOrganizer.h"

#include <vector>

// Generate the final organization report.
void generateReport(
    const std::vector<FileInfo>& files,
    const std::vector<std::vector<FileInfo>>& duplicates,
    const std::vector<OrganizationResult>& results
);

#endif
