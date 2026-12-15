#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QGridLayout>
#include <QVector>
#include <memory>
#include <optional>
#include <utility>
#include "BoardGame_Framework.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
private:
    struct GameInfo { QString id, title, howTo; };
    QStackedWidget *pages{};
    QWidget *homePage{}, *setupPage{}, *playPage{};
    QVector<GameInfo> games;
    GameInfo selectedGame;
    QLineEdit *name1{}, *name2{};
    QComboBox *type1{}, *type2{};
    QLabel *gameTitle{}, *turnLabel{};
    QWidget *boardHost{};
    QGridLayout *boardLayout{};
    QVector<QVector<QPushButton*>> cells;
    std::shared_ptr<bgf::Board<char>> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    std::shared_ptr<bgf::Board<int>> numBoard;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> numPlayers;
    std::unique_ptr<bgf::GameEngine<int>> numEngine;

    std::optional<std::pair<int,int>> selectedOrigin;

    QWidget *makeHomePage();
    QWidget *makeSetupPage();
    QWidget *makePlayPage();
    void showSetup(const GameInfo &game);
    void startGame();
    void buildBoard();
    void refreshBoard();
    void handleCell(int row, int col);
    void runComputerTurn();
    void updateStatus();
    std::shared_ptr<bgf::Player<char>> makePlayer(int index, char symbol);
    std::shared_ptr<bgf::Player<int>> makeNumPlayer(int index, int id);
    QString cellStyle(char value) const;
    bool isFourByFour() const;
    bool isPyramidInvalidCell(int row, int col) const;
};