//
// Created by 33441 on 2025/11/9.
//

#ifndef VARIFYSERVER_LOGICSYSTEM_H
#define VARIFYSERVER_LOGICSYSTEM_H
#include "const.h"
//不能在头文件中互引用
class HttpConnection;
typedef std::function<void(std::shared_ptr<HttpConnection>)>HttpHandler;

class LogicSystem : public Singleton<LogicSystem>{
    friend class Singleton<LogicSystem>;
public:
    ~LogicSystem() = default;
    bool HandleGet(std::string path, std::shared_ptr<HttpConnection> con);
    void RegGet(std::string url, HttpHandler handler);
private:
    LogicSystem();
    std::map<std::string, HttpHandler> _post_handlers;
    std::map<std::string, HttpHandler> _get_handlers;
};


#endif //VARIFYSERVER_LOGICSYSTEM_H
