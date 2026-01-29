#ifndef __CONTROLLER_H__
#define __CONTROLLER_H__
#include "items.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <variant>
#include <map>
#include <memory>
#include <string>
#include <cctype>
#include <stdexcept>
#include <variant>

extern Project project;

class OptionLib {
public:
    OptionLib() = default;
    std::pair<bool, std::variant<int, double, std::string>> findOption(const std::string& opt) const;
    void addOption(const std::string& optionName, std::variant<int, double, std::string> option);
    void setOption(const std::string& optionName, std::variant<int,double,std::string> option);
    const std::map<std::string, std::variant<int, double, std::string>>& options() const;

private:
    std::map<std::string, std::variant<int, double, std::string>> m_optLib;
};

class Command {
public:
    Command() = default;
    virtual void execute(Project& p) = 0; ///executey saxi hamar
    virtual ~Command() = default;
    virtual void showCommands(int indent = 0) const {} // extra
    virtual void showOptions(int indent = 0) const {}
    virtual void set_lib(std::shared_ptr<class CommandLib> lib) {} // extra
    virtual std::pair<bool, std::shared_ptr<Command>> findCommand(const std::string& comName) {return {false, nullptr};}; // extra
    virtual std::pair<bool, std::variant<int, double, std::string>> findOption(const std::string& optName) const {return {false, std::variant<int,double,std::string>(0)};};
    virtual void setOption(const std::string& optName, std::variant<int,double,std::string> value) {}
    virtual bool isEnd() const { return false; } // extra
};

class Save : public Command {
public:
    Save();
    void execute(Project& p) override;
    std::pair<bool, std::variant<int, double, std::string>> findOption(const std::string& optName) const override;
    void showOptions(int indent = 0) const override;
    void setOption(const std::string& optName, std::variant<int,double,std::string> value) override;
private:
    OptionLib m_opt;
};

class End : public Command {
public: 
    void execute(Project& p) override {};

    bool isEnd() const override { return true; }
};

class AddShape : public Command {
public:
    AddShape();
    void showCommands(int indent = 0) const override;
    void execute(Project& p) override {};
    std::pair<bool, std::shared_ptr<Command>> findCommand(const std::string& comName) override;

private:
    std::map<std::string, std::shared_ptr<Command>> m_comLib;
};

class AddRect : public Command {
public:
    AddRect();
    std::pair<bool, std::variant<int, double, std::string>> findOption(const std::string& optName) const override;
    void setOption(const std::string& optName, std::variant<int,double,std::string> value) override;
    void showOptions(int indent = 0) const override;
    void execute(Project& p) override;

private:
    OptionLib m_opt;
};

class RemoveShape : public Command {
public:
    RemoveShape();
    std::pair<bool, std::variant<int, double, std::string>> findOption(const std::string& optName) const override;
    void setOption(const std::string& optName, std::variant<int,double,std::string> value) override;
    void showOptions(int indent = 0) const override;
    void execute(Project& p) override;

private:
    OptionLib m_opt;
};

class AddSlide : public Command {
public:
    AddSlide();
    std::pair<bool, std::variant<int, double, std::string>> findOption(const std::string& optName) const override;
    void setOption(const std::string& optName, std::variant<int,double,std::string> value) override;
    void showOptions(int indent = 0) const override;
    void execute(Project& p) override;

private:
    OptionLib m_opt;
};

class RemoveSlide : public Command {
public:
    RemoveSlide();
    std::pair<bool, std::variant<int, double, std::string>> findOption(const std::string& optName) const override;
    void setOption(const std::string& optName, std::variant<int,double,std::string> value) override;
    void showOptions(int indent = 0) const override;
    void execute(Project& p) override;

private:
    OptionLib m_opt;
};

class Help : public Command {
public:
    void execute(Project& p) override;
    void set_lib(std::shared_ptr<CommandLib> lib) override;
private:
    std::shared_ptr<CommandLib> m_allComLib;
};

class CommandLib {
public:
    CommandLib();
    std::pair<bool, std::shared_ptr<class Command>> findCommand(const std::string& command);
    const std::map<std::string, std::shared_ptr<Command>>& commands() const;
    void showCommandLib(int indent = 0) const;

private:
    std::map<std::string, std::shared_ptr<class Command>> m_comLib;
};

///////////////////////////////////////////////////////////////////////////////////

class Parser {
public:
    Parser();
    std::vector<std::string> parse(std::istream& in);
    std::shared_ptr<Command> validate();

private:
    void tokenize(const std::string& comLine);

private:
    std::vector<std::string> m_tokens;
    std::shared_ptr<CommandLib> m_comLib;
};

class Controller {
public:
    void run(std::istream& in);

private:
    Parser m_parser;
};


#endif //__CONTROLLER_H__