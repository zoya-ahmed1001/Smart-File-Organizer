#include "FileOrganizer.h"
#include <filesystem>
#include <system_error>
#include <exception>

namespace fs = std::filesystem;

std::vector<OrganizationResult> organizeFiles(
    const std::vector<FileInfo>& files,
    const std::vector<std::string>& destinationPaths,
    bool confirmed
) {
    std::vector<OrganizationResult> results;

    if (files.size() != destinationPaths.size()) {
        return results;
    }

    for (std::size_t i = 0; i < files.size(); ++i) {
        OrganizationResult result;

        result.sourcePath = files[i].path;
        result.destinationPath = destinationPaths[i];

        if (!confirmed) {
            result.status = "Skipped";
            result.reason = "Operation cancelled by user";
            results.push_back(result);
            continue;
        }

        try {
            fs::path source(files[i].path);
            fs::path destination(destinationPaths[i]);

            if (!fs::exists(source) || !fs::is_regular_file(source)) {
                result.status = "Skipped";
                result.reason = "Source file does not exist";
            }
            else if (fs::exists(destination)) {
                result.status = "Skipped";
                result.reason = "Destination file already exists";
            }
            else {
                std::error_code error;

                bool copied = fs::copy_file(
                    source,
                    destination,
                    fs::copy_options::none,
                    error
                );

                if (!copied || error) {
                    result.status = "Skipped";
                    result.reason = error ? error.message() : "File copy failed";
                }
                else {
                    fs::remove(source, error);

                    if (error) {
                        result.status = "Skipped";
                        result.reason = "File copied but source removal failed: " + error.message();
                    }
                    else {
                        result.status = "Moved";
                        result.reason = "File moved successfully";
                    }
                }
            }
        }
        catch (const fs::filesystem_error& error) {
            result.status = "Skipped";
            result.reason = error.what();
        }
        catch (const std::exception& error) {
            result.status = "Skipped";
            result.reason = error.what();
        }

        results.push_back(result);
    }

    return results;
}
