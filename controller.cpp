#include "controller.h"
#include <string>
#include <stdexcept>
#include <cctype>

Project project;

AddShape::AddShape() {
    std::shared_ptr<class Command> add_rect = std::make_shared<class AddRect>();
    m_comLib.insert({"-add_rect", add_rect});
}

AddRect::AddRect() 
{
    double llx;
    m_opt.addOption("-llx", llx = 0.0);
    double lly;
    m_opt.addOption("-lly", lly = 0.0);
    double urx;
    m_opt.addOption("-urx", urx = 0.0);
    double ury;
    m_opt.addOption("-ury", ury = 0.0);
    int id = 1;
    m_opt.addOption("-slide_id", id);
}

RemoveShape::RemoveShape() {
    int slide_id = 1;
    m_opt.addOption("-slide_id", slide_id);
    int shape_id = 1;
    m_opt.addOption("-shape_id", shape_id);
}

std::pair<bool, std::variant<int, double, std::string>> RemoveShape::findOption(const std::string& optName) const {
    return m_opt.findOption(optName);
}

std::pair<bool, std::variant<int, double, std::string>> AddRect::findOption(const std::string& optName) const {
    return m_opt.findOption(optName);
}

void AddRect::showOptions(int indent) const {
    for (auto& elem : m_opt.options()) {
        std::cout << std::string(indent, ' ') << "option: " << elem.first << std::endl;
    }
}

void RemoveShape::showOptions(int indent) const {
    for (auto& elem : m_opt.options()) {
        std::cout << std::string(indent, ' ') << "option: " << elem.first << std::endl;
    }
}

void AddSlide::showOptions(int indent) const {
    for (auto& elem : m_opt.options()) {
        std::cout << std::string(indent, ' ') << "option: " << elem.first << std::endl;
    }
}

void RemoveSlide::showOptions(int indent) const {
    for (auto& elem : m_opt.options()) {
        std::cout << std::string(indent, ' ') << "option: " << elem.first << std::endl;
    }
}

void AddShape::showCommands(int indent) const {
    for (auto& elem : m_comLib) {
        std::cout << std::string(indent, ' ') << "command: " << elem.first << std::endl;
        elem.second->showCommands(indent + 4);
        elem.second->showOptions(indent + 4);
    }
}

std::pair<bool, std::shared_ptr<Command>> AddShape::findCommand(const std::string& comName) {
    auto it = m_comLib.find(comName);
    if (it == m_comLib.end()) {
        return {false, nullptr};
    }
    return {true, it->second};
}

std::pair<bool, std::variant<int, double, std::string>> OptionLib::findOption(const std::string& opt) const {
    auto it = m_optLib.find(opt);
    if (it == m_optLib.end()) {
        return {false, std::variant<int,double,std::string>(0)};
    }
    return {true, it->second};
}

void OptionLib::addOption(const std::string& optionName, std::variant<int, double, std::string> option) {
    m_optLib.insert({optionName, option});
}

void OptionLib::setOption(const std::string& optionName, std::variant<int,double,std::string> option) {
    auto it = m_optLib.find(optionName);
    if (it == m_optLib.end()) {
        throw std::runtime_error("Option not found: " + optionName);
    }
    it->second = option;
}


const std::map<std::string, std::variant<int, double, std::string>>& OptionLib::options() const {
    return m_optLib;
}

CommandLib::CommandLib() {
    std::shared_ptr<class Command> add_shape = std::make_shared<class AddShape>(); 
    m_comLib.insert({"-add_shape", add_shape});

    std::shared_ptr<class Command> remove_shape = std::make_shared<class RemoveShape>(); 
    m_comLib.insert({"-remove_shape", remove_shape});

    std::shared_ptr<class Command> add_slide = std::make_shared<class AddSlide>(); 
    m_comLib.insert({"-add_slide", add_slide});

    std::shared_ptr<class Command> remove_slide = std::make_shared<class RemoveSlide>(); 
    m_comLib.insert({"-remove_slide", remove_slide});

    std::shared_ptr<Command> help = std::make_shared<Help>(); 
    m_comLib.insert({"-help", help});

    std::shared_ptr<Command> end = std::make_shared<End>(); 
    m_comLib.insert({"-end", end});

    std::shared_ptr<Command> save = std::make_shared<Save>(); 
    m_comLib.insert({"-save", save});
}

Save::Save() {
    std::string filename = "default.txt";
    m_opt.addOption("-filename", filename);

    std::string format = "txt";
    m_opt.addOption("-format", format);
}

void Save::showOptions(int indent) const {
    for (auto& elem : m_opt.options()) {
        std::cout << std::string(indent, ' ') << "option: " << elem.first << std::endl;
    }
}

std::pair<bool, std::variant<int, double, std::string>> Save::findOption(const std::string& optName) const {
    return m_opt.findOption(optName);  
} 

void Save::execute(Project& p) {
    if (std::get<std::string>(findOption("-format").second) == "csv") {
        p.csv_serialize(std::get<std::string>(findOption("-filename").second));
    }
}

void Save::setOption(const std::string& optName, std::variant<int,double,std::string> value) {
    m_opt.setOption(optName, value);
}

const std::map<std::string, std::shared_ptr<Command>>& CommandLib::commands() const {
    return m_comLib;
}

std::pair<bool, std::shared_ptr<class Command>> CommandLib::findCommand(const std::string& command) {
    auto it = m_comLib.find(command);
    if (it == m_comLib.end()) {
        return {false, nullptr};
    }
    return {true, it->second};
}

void CommandLib::showCommandLib(int indent) const {
    for(auto& elem : m_comLib) {
        std::cout << std::string(indent, ' ') << "command: " << elem.first << std::endl;
        elem.second->showCommands(indent + 4);
        elem.second->showOptions(indent + 4);
    }
}

AddSlide::AddSlide() {
    int id = 1;
    m_opt.addOption("-id", id);
}

std::pair<bool, std::variant<int, double, std::string>> AddSlide::findOption(const std::string& optName) const {
    return m_opt.findOption(optName);
}

void AddSlide::execute(Project& p) {
    auto opt = findOption("-id");
    if (opt.first) {
        int id = std::get<int>(opt.second);
        p.addSlide(id);
    }

}

RemoveSlide::RemoveSlide() {
    int id = 1;
    m_opt.addOption("-id", id);
}

std::pair<bool, std::variant<int, double, std::string>> RemoveSlide::findOption(const std::string& optName) const {
    return m_opt.findOption(optName);
}

void RemoveSlide::execute(Project& p) {
    auto opt = findOption("-id");
    if (opt.first) {
        int id = std::get<int>(opt.second);
        p.removeSlide(id);
    }
}

void Help::set_lib(std::shared_ptr<CommandLib> lib) {
    m_allComLib = lib;
}

void AddRect::execute(Project& p) {
    std::shared_ptr<Shape> r = std::make_shared<Rectangle>(
        std::pair<double,double>{std::get<double>(findOption("-llx").second), std::get<double>(findOption("-lly").second)},
        std::pair<double,double>{std::get<double>(findOption("-urx").second), std::get<double>(findOption("-ury").second)});
    p.getSlide(std::get<int>(findOption("-slide_id").second)).addShape(r);
}

void AddRect::setOption(const std::string& optName, std::variant<int,double,std::string> value) {
    m_opt.setOption(optName, value);
}

void RemoveShape::execute(Project& p) {
    p.getSlide(std::get<int>(findOption("-slide_id").second)).removeShape(std::get<int>(findOption("-shape_id").second));
}

void RemoveShape::setOption(const std::string& optName, std::variant<int,double,std::string> value) {
    m_opt.setOption(optName, value);
}


void AddSlide::setOption(const std::string& optName, std::variant<int,double,std::string> value) {
    m_opt.setOption(optName, value);
}

void RemoveSlide::setOption(const std::string& optName, std::variant<int,double,std::string> value) {
    m_opt.setOption(optName, value);
}

void Help::execute(Project& p) {
    m_allComLib->showCommandLib();
}

/////////////////////////////
Parser::Parser() 
    :m_tokens{}
    ,m_comLib{std::make_shared<CommandLib>()}
{
    auto res = m_comLib->findCommand("-help");
    if (res.first) {
        res.second->set_lib(m_comLib);
    }
}

std::vector<std::string> Parser::parse(std::istream& in) {
    std::string command_line;
    if (!std::getline(in, command_line)) {
        return {};
    }
    tokenize(command_line);
    validate();
    return m_tokens;
}


void Parser::tokenize(const std::string& command_line) {
    m_tokens.clear();
    std::string word;
    for(int i = 0; i < command_line.size(); ++i){
        if(!std::isspace(command_line[i])){
            word += command_line[i];
        }
        else{
            m_tokens.push_back(word);
            word = "";
        }
    }

    if(!word.empty()){
        m_tokens.push_back(word);
    }
}

bool possiblestoi(const std::string& text) {
    for (int i = 0; i < text.length(); ++i) {
        if (text[i] < '0' || text[i] > '9') return false;
    }
    return true;
}

bool possiblestod(const std::string& text) {
    if (text.empty()) return false;
    int dots = 0;
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') start = 1;
    for (size_t i = start; i < text.size(); ++i) {
        if (text[i] == '.') {
            ++dots;
            if (dots > 1) return false;
        } else if (text[i] < '0' || text[i] > '9') return false;
    }
    return true;
}

std::shared_ptr<Command> Parser::validate() {
    if (m_tokens.empty()) {
        return nullptr;
    }
    auto mainRes = m_comLib->findCommand(m_tokens[0]);
    if (mainRes.first && m_tokens[0] == "-end") {
        return mainRes.second;
    }

    if (!mainRes.first) {
        throw std::runtime_error("invalid command: " + m_tokens[0]);
    }
    auto mainCmd = mainRes.second;

    if (m_tokens.size() >= 2) {
        auto subRes = mainCmd->findCommand(m_tokens[1]);
        if (subRes.first) {
            auto target = subRes.second;
           
            for (size_t i = 2; i + 1 < m_tokens.size(); i += 2) {
                const std::string opt = m_tokens[i];
                const std::string val = m_tokens[i+1];
                auto optCheck = target->findOption(opt);
                if (!optCheck.first) throw std::runtime_error("invalid option: " + opt);
                if (opt == "-slide_id" || opt == "-shape_id" || opt == "-id") {
                    if (!possiblestoi(val)) throw std::runtime_error("invalid integer value: " + val);
                    int v = std::stoi(val);
                    target->setOption(opt, v);
                } else {
                    if (!possiblestod(val)) throw std::runtime_error("invalid numeric value: " + val);
                    double v = std::stod(val);
                    target->setOption(opt, v);
                }
            }
            return target;
        } else {

            auto target = mainCmd;
            for (size_t i = 1; i + 1 < m_tokens.size(); i += 2) {
                const std::string opt = m_tokens[i];
                const std::string val = m_tokens[i+1];
                auto optCheck = target->findOption(opt);
                if (!optCheck.first) throw std::runtime_error("invalid option: " + opt);
                if (opt == "-slide_id" || opt == "-shape_id" || opt == "-id") {
                    if (!possiblestoi(val)) throw std::runtime_error("invalid integer value: " + val);
                    int v = std::stoi(val);
                    target->setOption(opt, v);
                } 
                else if (opt == "-filename" || opt == "-format") {
                    target->setOption(opt, val);
                }
                else {
                    if (!possiblestod(val)) throw std::runtime_error("invalid numeric value: " + val);
                    double v = std::stod(val);
                    target->setOption(opt, v);
                }
            }
            return target;
        }
    }
    return mainCmd;
}

void Controller::run(std::istream& in) {
    while (true) {
        try {
            m_parser.parse(in);
            auto cmd = m_parser.validate();
            if (cmd == nullptr) {
                return;
            }
            cmd->execute(project);
            if (cmd->isEnd()) {
                return;
            }
        } catch (const std::exception& e) {
            std::cout << e.what() << std::endl;
        }
    }
}