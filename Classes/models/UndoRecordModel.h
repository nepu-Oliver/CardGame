#ifndef CARDGAME_UNDORECORDMODEL_H
#define CARDGAME_UNDORECORDMODEL_H

#include <string>

class UndoRecordModel {
public:
    UndoRecordModel();
    void setActionName(const std::string& actionName);
    void setPayload(const std::string& payload);
    const std::string& getActionName() const;
    const std::string& getPayload() const;

private:
    std::string _actionName;
    std::string _payload;
};

#endif // CARDGAME_UNDORECORDMODEL_H
