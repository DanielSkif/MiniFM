#pragma once
#include "ICommand.h"
#include "FileSystemService.h"

class RenameCommand : public ICommand {
public:
    explicit RenameCommand(const FileSystemService& fs);
    std::string name() const override;
    std::string help() const override;
    void execute(const Command& cmd, AppContext& ctx) override;
private:
    const FileSystemService& fs;
};