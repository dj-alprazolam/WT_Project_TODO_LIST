#include <gtest/gtest.h>
#include <Wt/Test/WTestEnvironment.h>
#include <Wt/WApplication.h>
#include <Wt/WStandardItemModel.h>
#include <Wt/WDateTime.h>
#include <Wt/Dbo/backend/Sqlite3.h>
#include <Wt/Dbo/Dbo.h>
#include <memory>
#include <vector>
#include <exception>

#include "data.hpp"
#include "operation.hpp"
#include "add_task.hpp"
#include "delete_task.hpp"
#include "update_task.hpp"
#include "completed_task.hpp"

class TaskTest : public ::testing::Test {
protected:
    void SetUp() override {
        env_ = std::make_unique<Wt::Test::WTestEnvironment>();
        app_ = std::make_unique<Wt::WApplication>(*env_);

        sqlite3_ = std::make_unique<Wt::Dbo::backend::Sqlite3>(":memory:");
        session_.setConnection(std::move(sqlite3_));
        session_.mapClass<data>("data");
        session_.createTables();

        model_ = std::make_unique<Wt::WStandardItemModel>(0, 5);
    }

    std::unique_ptr<Wt::Test::WTestEnvironment> env_;
    std::unique_ptr<Wt::WApplication> app_;
    std::unique_ptr<Wt::Dbo::backend::Sqlite3> sqlite3_;
    Wt::Dbo::Session session_;
    std::unique_ptr<Wt::WStandardItemModel> model_;

    long long onlyId() {
        Wt::Dbo::Transaction t(session_);
        auto collection = session_.find<data>().resultList();
        std::vector<dataptr> items(collection.begin(), collection.end());
        return items[0].id();
    }
};
// добавление задачи 
TEST_F(TaskTest, AddTask) {
    TaskContext ctt(session_, *model_);
    ctt.setText("Buy milk").setDeadline(Wt::WDateTime::currentDateTime());

    add_task().exe(ctt);

    EXPECT_EQ(model_->rowCount(), 1);
    Wt::Dbo::Transaction t(session_);
    auto collection = session_.find<data>().resultList();
    std::vector<dataptr> items(collection.begin(), collection.end());
    ASSERT_EQ(items.size(), 1u);
    EXPECT_EQ(items[0]->getText(), "Buy milk");
}
// удаление задчаи 
TEST_F(TaskTest, DeleteTask) {
    TaskContext addCtt(session_, *model_);
    addCtt.setText("ToDelete").setDeadline(Wt::WDateTime::currentDateTime());
    add_task().exe(addCtt);

    long long id = onlyId();

    TaskContext delCtt(session_, *model_);
    delCtt.setId(id).setRow(0);
    delete_task().exe(delCtt);

    EXPECT_EQ(model_->rowCount(), 0);

    Wt::Dbo::Transaction t(session_);
    auto res = session_.find<data>().where("id = ?").bind(id).resultList();
    EXPECT_TRUE(res.begin() == res.end());
}
// обновление задачи 
TEST_F(TaskTest, UpdateTask) {
    TaskContext addCtt(session_, *model_);
    addCtt.setText("Old").setDeadline(Wt::WDateTime::currentDateTime());
    add_task().exe(addCtt);

    long long id = onlyId();

    TaskContext updCtt(session_, *model_);
    updCtt.setId(id).setText("New");
    UpdateTask().exe(updCtt);

    Wt::Dbo::Transaction t(session_);
    EXPECT_EQ(session_.load<data>(id)->getText(), "New");
}
// выполение задачи 
TEST_F(TaskTest, CompleteTask) {
    TaskContext addCtt(session_, *model_);
    addCtt.setText("HW").setDeadline(Wt::WDateTime::currentDateTime());
    add_task().exe(addCtt);

    long long id = onlyId();

    TaskContext compCtt(session_, *model_);
    compCtt.setId(id).setDone(true);
    completed_task().exe(compCtt);

    Wt::Dbo::Transaction t(session_);
    EXPECT_TRUE(session_.load<data>(id)->getComple());
}