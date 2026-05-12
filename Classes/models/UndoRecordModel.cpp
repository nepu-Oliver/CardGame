#include "models/UndoRecordModel.h"

UndoRecordModel::UndoRecordModel() = default;
void UndoRecordModel::setActionName(const std::string& actionName) { _actionName = actionName; }
void UndoRecordModel::setPayload(const std::string& payload) { _payload = payload; }
const std::string& UndoRecordModel::getActionName() const { return _actionName; }
const std::string& UndoRecordModel::getPayload() const { return _payload; }
