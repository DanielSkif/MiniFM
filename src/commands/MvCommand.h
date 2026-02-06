#pragma once
#include "ICommand.h"
#include "FileSystemService.h"

class MvCommand : public ICommand {
public:
    explicit MvCommand(const FileSystemService& fs);
    std::string name() const override;
    std::string help() const override;
    void execute(const Command& cmd, AppContext& ctx) override;
private:
    const FileSystemService& fs;
};