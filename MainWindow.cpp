#include "MainWindow.h"
#include "connect_4.h"
#include "Diamond_Game.h"
#include "FiveByFive_Game.h"
#include "FourByFour_XO.h"
#include "Infinity_XO.h"
#include "Memory_XO.h"
#include "Misere_Game.h"
#include "XO_Game.h"
#include "numerical_XO.h"
#include "Pyramid_XO.h"
#include "SUS.h"
#include "Word_Game.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QMessageBox>
#include <QScrollArea>
#include <QSpacerItem>
#include <QFont>
#include <QInputDialog>
#include <QRegularExpression>

namespace {

const QString BG = "#0B0B14";
const QString CARD = "#171729";
const QString TEAL = "#0F8794";
const QString PURPLE = "#8B5CF6";
const QString ACCENT = "#C084FC";
const QString TEXT = "#F4F2FA";
const QString MUTED = "#B8B5C8";

QString baseStyle() {
    return QString(
        "QWidget{background:%1;color:%2;font-family:'Segoe UI';}"
        "QLabel{background:transparent;border:none;}"
        "QPushButton{background:%3;color:%2;border:1px solid #34344D;border-radius:14px;padding:12px 18px;font-size:15px;}"
        "QPushButton:hover{border:1px solid %4;background:#24243A;}"
        "QLineEdit,QComboBox{background:#10101D;color:%2;border:1px solid #44435D;border-radius:10px;padding:11px;font-size:14px;}"
        "QComboBox QAbstractItemView{background:#171729;color:%2;selection-background-color:%4;}"
    ).arg(BG, TEXT, CARD, PURPLE);
}

QLabel *heading(const QString &s, int size) {
    auto *l = new QLabel(s);
    QFont f("Segoe UI", size, QFont::DemiBold);
    l->setFont(f);
    l->setAlignment(Qt::AlignCenter);
    l->setStyleSheet("background:transparent;border:none;");
    return l;
}

QPushButton *actionButton(const QString &s) {
    auto *b = new QPushButton(s);
    b->setMinimumHeight(48);
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Gamepo");
    resize(1180, 760);
    setMinimumSize(900, 620);
    setStyleSheet(baseStyle());

    games = {
        {"connect4", "Connect Four", "Players take turns dropping a disc into one of seven columns. The disc falls to the lowest empty position. Connect four of your symbols horizontally, vertically, or diagonally to win."},
        {"diamond", "Diamond Tic-Tac-Toe", "Take turns placing your symbol in an empty cell of the diamond-shaped board. Follow the game's special line-building rule: create both a line of three and a line of four in different directions to win."},
        {"five", "5 x 5 Tic-Tac-Toe", "Players take turns filling the 5 by 5 board. A sequence is any three identical symbols in a straight horizontal, vertical, or diagonal line. After 24 moves, the player with more sequences of three wins; fewer sequences loses, and an equal count is a draw."},
        {"four", "4 x 4 Moving XO", "Each player starts with four pieces on the board. Select one of your pieces, then select an empty cell directly above, below, left, or right of it. Make a line of three to win."},
        {"infinity", "Infinity XO", "Take turns placing X and O on the 3 by 3 board. After the sixth move, every new move removes the oldest mark from the board. Make a row, column, or diagonal of three to win. If no one wins by the 100-move limit, the game is a draw."},
        {"memory", "Memory XO", "Take turns choosing hidden cells. Previously placed symbols are concealed by the game, so remember your moves and use that information to complete a row, column, or diagonal."},
        {"misere", "Misere Tic-Tac-Toe", "Take turns placing X and O on the 3 by 3 board. Unlike classic Tic-Tac-Toe, completing a row, column, or diagonal of three of your own symbols makes you lose. Avoid making three in a row."},
        {"xo", "Classic XO", "Take turns placing X and O on the 3 by 3 board. Make a row, column, or diagonal of three identical symbols to win."},
        {"numerical", "Numerical XO", "Player 1 places odd numbers (1, 3, 5, 7, 9) and Player 2 places even numbers (2, 4, 6, 8) on the 3 by 3 board without repeating numbers. Complete a row, column, or diagonal with sum 15 to win."},
        {"pyramid", "Pyramid XO", "Take turns placing X and O on the pyramid-shaped board. Complete three in a row horizontally, vertically, or diagonally to win."},
        {"sus", "SUS Game", "Player 1 places S and Player 2 places U on the 3 by 3 board. Forming an S-U-S sequence in a row, column, or diagonal scores a point. After 9 moves, the player with the higher score wins."},
        {"word", "Word XO", "Take turns placing uppercase letters on the 3 by 3 board. Form a valid English word from dic.txt in any row, column, or diagonal of three letters to win."}
    };

    pages = new QStackedWidget(this);
    setCentralWidget(pages);

    homePage = makeHomePage();
    setupPage = makeSetupPage();
    playPage = makePlayPage();

    pages->addWidget(homePage);
    pages->addWidget(setupPage);
    pages->addWidget(playPage);
    pages->setCurrentWidget(homePage);
}

QWidget *MainWindow::makeHomePage() {
    auto *page = new QWidget;
    auto *root = new QVBoxLayout(page);
    root->setContentsMargins(36, 28, 36, 28);
    root->setSpacing(18);

    root->addWidget(heading("Welcome to Gamepo", 30));

    auto *sub = heading("Choose the game", 19);
    sub->setStyleSheet("color:#D7D2E6;background:transparent;border:none;");
    root->addWidget(sub);

    auto *panel = new QFrame;
    panel->setStyleSheet("QFrame{background:" + CARD + ";border:1px solid #34344D;border-radius:24px;}");

    auto *grid = new QGridLayout(panel);
    grid->setContentsMargins(26, 26, 26, 26);
    grid->setHorizontalSpacing(18);
    grid->setVerticalSpacing(18);

    for (int i = 0; i < games.size(); ++i) {
        auto *b = actionButton(games[i].title);
        b->setMinimumSize(180, 105);
        b->setStyleSheet(
            QString("QPushButton{background:#1D1D32;border:1px solid #45415D;border-radius:20px;color:%1;font-size:17px;font-weight:600;padding:15px;}"
                    "QPushButton:hover{background:#292443;border:2px solid %2;}")
                .arg(i % 2 ? ACCENT : TEAL, PURPLE)
        );
        connect(b, &QPushButton::clicked, this, [this, i] { showSetup(games[i]); });
        grid->addWidget(b, i / 4, i % 4);
    }

    root->addWidget(panel, 1);
    return page;
}

QWidget *MainWindow::makeSetupPage() {
    auto *page = new QWidget;
    auto *root = new QVBoxLayout(page);
    root->setContentsMargins(42, 26, 42, 24);
    root->setSpacing(18);

    auto *topRow = new QHBoxLayout;
    topRow->addStretch(1);

    auto *titleBox = new QFrame;
    titleBox->setMinimumWidth(420);
    titleBox->setStyleSheet("QFrame{background:" + CARD + ";border:1px solid #3B3854;border-radius:22px;}");
    auto *titleLayout = new QVBoxLayout(titleBox);
    titleLayout->setContentsMargins(28, 18, 28, 18);

    gameTitle = heading("Game setup", 28);
    gameTitle->setStyleSheet("color:" + TEXT + ";font-weight:700;background:transparent;border:none;");
    titleLayout->addWidget(gameTitle);

    topRow->addWidget(titleBox);
    topRow->addStretch(1);
    root->addLayout(topRow);

    auto *mainRow = new QHBoxLayout;
    mainRow->setSpacing(24);

    auto makePlayerCard = [this](const QString &playerHeader, QLineEdit **name, QComboBox **type) {
        auto *card = new QFrame;
        card->setStyleSheet("QFrame{background:" + CARD + ";border:1px solid #3B3854;border-radius:24px;}");
        auto *v = new QVBoxLayout(card);
        v->setContentsMargins(24, 22, 24, 22);
        v->setSpacing(16);

        auto *headerLbl = heading(playerHeader, 19);
        headerLbl->setStyleSheet("color:" + ACCENT + ";font-weight:700;background:transparent;border:none;");
        v->addWidget(headerLbl);

        auto *nameRow = new QHBoxLayout;
        nameRow->setSpacing(14);
        auto *nameLbl = new QLabel("Name");
        nameLbl->setMinimumWidth(62);
        nameLbl->setStyleSheet("font-size:16px;font-weight:600;color:" + TEXT + ";background:transparent;border:none;");
        auto *n = new QLineEdit;
        n->setPlaceholderText("Enter player name");
        *name = n;
        nameRow->addWidget(nameLbl);
        nameRow->addWidget(n, 1);
        v->addLayout(nameRow);

        auto *typeRow = new QHBoxLayout;
        typeRow->setSpacing(14);
        auto *typeLbl = new QLabel("type");
        typeLbl->setMinimumWidth(62);
        typeLbl->setStyleSheet("font-size:16px;font-weight:600;color:" + TEXT + ";background:transparent;border:none;");

        auto *typeBox = new QFrame;
        typeBox->setStyleSheet("QFrame{background:#10101D;border:1px solid #44435D;border-radius:16px;}");
        auto *typeLayout = new QVBoxLayout(typeBox);
        typeLayout->setContentsMargins(14, 14, 14, 14);
        typeLayout->setSpacing(10);

        auto *t = new QComboBox;
        t->addItem("Human", int(bgf::PlayerType::HUMAN));
        t->addItem("Random Computer", int(bgf::PlayerType::RANDOM));
        t->addItem("Smart AI", int(bgf::PlayerType::AI));
        t->hide();
        *type = t;

        auto *btn1 = actionButton("Human");
        auto *btn2 = actionButton("Random Computer");
        auto *btn3 = actionButton("Smart AI");

        auto applySelection = [t, btn1, btn2, btn3](int idx) {
            t->setCurrentIndex(idx);
            QString selected =
                "QPushButton{background:#292443;color:" + TEXT + ";border:1px solid " + PURPLE +
                ";border-radius:12px;padding:11px;font-size:15px;font-weight:700;}"
                "QPushButton:hover{background:#312B52;border:1px solid " + ACCENT + ";}";
            QString normal =
                "QPushButton{background:#171729;color:" + MUTED + ";border:1px solid #34344D;"
                "border-radius:12px;padding:11px;font-size:15px;font-weight:500;}"
                "QPushButton:hover{background:#212138;color:" + TEXT + ";border:1px solid " + PURPLE + ";}";
            btn1->setStyleSheet(idx == 0 ? selected : normal);
            btn2->setStyleSheet(idx == 1 ? selected : normal);
            btn3->setStyleSheet(idx == 2 ? selected : normal);
        };

        applySelection(0);
        connect(btn1, &QPushButton::clicked, this, [applySelection] { applySelection(0); });
        connect(btn2, &QPushButton::clicked, this, [applySelection] { applySelection(1); });
        connect(btn3, &QPushButton::clicked, this, [applySelection] { applySelection(2); });
        connect(t, QOverload<int>::of(&QComboBox::currentIndexChanged), this, applySelection);

        typeLayout->addWidget(t);
        typeLayout->addWidget(btn1);
        typeLayout->addWidget(btn2);
        typeLayout->addWidget(btn3);

        typeRow->addWidget(typeLbl, 0, Qt::AlignTop);
        typeRow->addWidget(typeBox, 1);
        v->addLayout(typeRow);
        v->addStretch(1);
        return card;
    };

    auto *centerCol = new QVBoxLayout;
    centerCol->setSpacing(18);
    centerCol->addStretch(1);

    auto *start = actionButton("Start");
    start->setMinimumSize(170, 64);
    start->setStyleSheet(
        "QPushButton{background:" + PURPLE + ";border:0;border-radius:18px;font-size:18px;font-weight:700;color:" + TEXT + ";}"
        "QPushButton:hover{background:" + ACCENT + ";}"
    );

    auto *how = actionButton("how to play");
    how->setMinimumSize(170, 54);
    how->setStyleSheet(
        "QPushButton{background:" + CARD + ";border:1px solid " + TEAL + ";border-radius:16px;font-size:15px;font-weight:600;color:" + TEXT + ";}"
        "QPushButton:hover{background:#24243A;border:1px solid " + ACCENT + ";}"
    );

    centerCol->addWidget(start, 0, Qt::AlignCenter);
    centerCol->addWidget(how, 0, Qt::AlignCenter);
    centerCol->addStretch(1);

    mainRow->addWidget(makePlayerCard("PLAYER 1  ·  X", &name1, &type1), 1);
    mainRow->addLayout(centerCol, 0);
    mainRow->addWidget(makePlayerCard("PLAYER 2  ·  O", &name2, &type2), 1);
    root->addLayout(mainRow, 1);

    auto *bottomRow = new QHBoxLayout;
    auto *back = actionButton("Back");
    back->setMinimumWidth(120);
    bottomRow->addWidget(back);
    bottomRow->addStretch(1);
    root->addLayout(bottomRow);

    connect(back, &QPushButton::clicked, this, [this] { pages->setCurrentWidget(homePage); });
    connect(how, &QPushButton::clicked, this, [this] {
        QMessageBox::information(this, selectedGame.title + " — How to Play", selectedGame.howTo);
    });
    connect(start, &QPushButton::clicked, this, &MainWindow::startGame);
    return page;
}

QWidget *MainWindow::makePlayPage() {
    auto *page = new QWidget;
    auto *root = new QVBoxLayout(page);
    root->setContentsMargins(30, 22, 30, 22);
    root->setSpacing(14);

    auto *top = new QHBoxLayout;
    auto *back = actionButton("← Games");
    turnLabel = new QLabel("Ready");
    turnLabel->setAlignment(Qt::AlignCenter);
    turnLabel->setStyleSheet("font-size:18px;font-weight:600;color:" + TEXT + ";background:transparent;border:none;");
    auto *restart = actionButton("New Game");

    top->addWidget(back);
    top->addStretch();
    top->addWidget(turnLabel, 2);
    top->addStretch();
    top->addWidget(restart);
    root->addLayout(top);

    boardHost = new QWidget;
    boardHost->setStyleSheet("background:#050508;border:1px solid #FFFFFF;border-radius:18px;");
    boardLayout = new QGridLayout(boardHost);
    boardLayout->setContentsMargins(22, 22, 22, 22);
    boardLayout->setSpacing(8);
    root->addWidget(boardHost, 1);

    connect(back, &QPushButton::clicked, this, [this] {
        engine.reset();
        board.reset();
        numEngine.reset();
        numBoard.reset();
        pages->setCurrentWidget(homePage);
    });
    connect(restart, &QPushButton::clicked, this, [this] { startGame(); });
    return page;
}

void MainWindow::showSetup(const GameInfo &game) {
    selectedGame = game;
    gameTitle->setText(game.title);
    name1->setText("Player 1");
    name2->setText("Player 2");
    type1->setCurrentIndex(0);
    type2->setCurrentIndex(0);
    pages->setCurrentWidget(setupPage);
}

std::shared_ptr<bgf::Player<char>> MainWindow::makePlayer(int index, char symbol) {
    const QString qname = (index == 0 ? name1 : name2)->text().trimmed();
    const std::string pname = (qname.isEmpty() ? QString("Player %1").arg(index + 1) : qname).toStdString();
    const auto kind = static_cast<bgf::PlayerType>((index == 0 ? type1 : type2)->currentData().toInt());

    if (kind == bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<char>>(pname, symbol);
    if (kind == bgf::PlayerType::HUMAN) return std::make_shared<bgf::Player<char>>(pname, symbol, bgf::PlayerType::HUMAN);
    if (selectedGame.id == "connect4") return std::make_shared<connect_4MinimaxPlayer>(pname, symbol);
    if (selectedGame.id == "diamond") return std::make_shared<DiamondAIPlayer>(pname, symbol);
    if (selectedGame.id == "five") return std::make_shared<FiveByFiveAIPlayer>(pname, symbol);
    if (selectedGame.id == "four") return std::make_shared<FourByFourAIPlayer>(pname, symbol);
    if (selectedGame.id == "infinity") return std::make_shared<InfinityAIPlayer>(pname, symbol);
    if (selectedGame.id == "memory") return std::make_shared<MemoryAIPlayer>(pname, symbol);
    if (selectedGame.id == "misere") return std::make_shared<MisereAIPlayer>(pname, symbol);
    if (selectedGame.id == "xo") return std::make_shared<XOMinimaxPlayer>(pname, symbol);
    if (selectedGame.id == "pyramid") return std::make_shared<PyramidAIPlayer>(pname, symbol);
    if (selectedGame.id == "sus") return std::make_shared<SUSMinimaxPlayer>(pname, symbol);
    return std::make_shared<bgf::RandomPlayer<char>>(pname, symbol);
}

std::shared_ptr<bgf::Player<int>> MainWindow::makeNumPlayer(int index, int id) {
    const QString qname = (index == 0 ? name1 : name2)->text().trimmed();
    const std::string pname = (qname.isEmpty() ? QString("Player %1").arg(index + 1) : qname).toStdString();
    const auto kind = static_cast<bgf::PlayerType>((index == 0 ? type1 : type2)->currentData().toInt());

    if (kind == bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<int>>(pname, id);
    if (kind == bgf::PlayerType::HUMAN) return std::make_shared<bgf::Player<int>>(pname, id, bgf::PlayerType::HUMAN);
    return std::make_shared<NumericalAIMinimaxPlayer>(pname, id);
}

bool MainWindow::isFourByFour() const {
    return selectedGame.id == "four";
}

bool MainWindow::isPyramidInvalidCell(int row, int col) const {
    if (selectedGame.id != "pyramid") return false;
    if (row == 0 && (col == 0 || col == 1 || col == 3 || col == 4)) return true;
    if (row == 1 && (col == 0 || col == 4)) return true;
    return false;
}

void MainWindow::startGame() {
    selectedOrigin.reset();
    board.reset();
    engine.reset();
    numBoard.reset();
    numEngine.reset();

    if (selectedGame.id == "numerical") {
        numBoard = std::make_shared<NumericalXO>();
        numPlayers = {makeNumPlayer(0, 1), makeNumPlayer(1, 2)};
        numEngine = std::make_unique<bgf::GameEngine<int>>(numBoard, numPlayers);
        gameTitle->setText(selectedGame.title);
        buildBoard();
        refreshBoard();
        pages->setCurrentWidget(playPage);
        runComputerTurn();
        return;
    }

    if (selectedGame.id == "connect4") board = std::make_shared<connect_4Board>();
    else if (selectedGame.id == "diamond") board = std::make_shared<DiamondBoard>();
    else if (selectedGame.id == "five") board = std::make_shared<FiveByFiveBoard>();
    else if (selectedGame.id == "four") board = std::make_shared<FourByFourBoard>();
    else if (selectedGame.id == "infinity") board = std::make_shared<InfinityBoard>();
    else if (selectedGame.id == "memory") board = std::make_shared<MemoryBoard>();
    else if (selectedGame.id == "misere") board = std::make_shared<MisereBoard>();
    else if (selectedGame.id == "xo") board = std::make_shared<XOBoard>();
    else if (selectedGame.id == "pyramid") board = std::make_shared<PyramidBoard>();
    else if (selectedGame.id == "sus") board = std::make_shared<SUSGame>();
    else if (selectedGame.id == "word") board = std::make_shared<WordBoard>();

    if (!board) {
        QMessageBox::warning(this, "Gamepo", "This game is not connected yet.");
        return;
    }

    char p1Sym = (selectedGame.id == "sus") ? 'S' : 'X';
    char p2Sym = (selectedGame.id == "sus") ? 'U' : 'O';
    players = {makePlayer(0, p1Sym), makePlayer(1, p2Sym)};
    engine = std::make_unique<bgf::GameEngine<char>>(board, players);

    gameTitle->setText(selectedGame.title);
    buildBoard();
    refreshBoard();
    pages->setCurrentWidget(playPage);
    runComputerTurn();
}

void MainWindow::buildBoard() {
    while (QLayoutItem *item = boardLayout->takeAt(0)) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }
    cells.clear();

    const int rows = (selectedGame.id == "numerical") ? numBoard->get_rows() : board->get_rows();
    const int cols = (selectedGame.id == "numerical") ? numBoard->get_columns() : board->get_columns();

    for (int r = 0; r < rows; ++r) {
        QVector<QPushButton *> row;
        for (int c = 0; c < cols; ++c) {
            auto *b = new QPushButton;
            b->setMinimumSize(62, 62);
            b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            b->setCursor(Qt::PointingHandCursor);
            boardLayout->addWidget(b, r, c);
            row.push_back(b);
            connect(b, &QPushButton::clicked, this, [this, r, c] { handleCell(r, c); });
        }
        cells.push_back(row);
    }
}

QString MainWindow::cellStyle(char value) const {
    QString color = TEXT;
    if (value == 'X' || value == 'S') color = "#75C9FF";
    else if (value == 'O' || value == 'U') color = "#FFD166";
    else if (value == '?') color = "#C084FC";
    else if (value == '#') color = "#454553";

    return QString(
        "QPushButton{background:#101017;color:%1;border:1px solid #F0F0F4;border-radius:9px;font-size:30px;font-weight:700;padding:2px;}"
        "QPushButton:hover{background:#20202B;border:2px solid #8B5CF6;}"
        "QPushButton:disabled{background:#101017;color:%1;border:1px solid #F0F0F4;}"
    ).arg(color);
}

void MainWindow::refreshBoard() {
    if (selectedGame.id == "numerical") {
        if (!numBoard || !numEngine) return;
        auto matrix = numBoard->get_display_matrix();
        for (int r = 0; r < cells.size(); ++r) {
            for (int c = 0; c < cells[r].size(); ++c) {
                int v = matrix[r][c];
                auto *b = cells[r][c];
                b->setVisible(true);
                b->setText(v == 0 ? QString() : QString::number(v));
                b->setStyleSheet(cellStyle(v == 0 ? ' ' : (v % 2 == 1 ? 'X' : 'O')));
                b->setEnabled(v == 0 && numEngine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                              numEngine->get_current_player().get_type() == bgf::PlayerType::HUMAN);
            }
        }
        updateStatus();
        return;
    }

    if (!board || !engine) return;
    auto matrix = board->get_display_matrix();
    for (int r = 0; r < cells.size(); ++r) {
        for (int c = 0; c < cells[r].size(); ++c) {
            char v = matrix[r][c];
            auto *b = cells[r][c];
            bool invalid = (v == '#') || isPyramidInvalidCell(r, c);
            b->setVisible(!invalid);
            b->setText((v == ' ' || v == '.' || invalid) ? QString() : QString(QChar::fromLatin1(v)));
            b->setStyleSheet(cellStyle(v));
            b->setEnabled(!invalid && engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                          engine->get_current_player().get_type() == bgf::PlayerType::HUMAN);
        }
    }
    updateStatus();
}

void MainWindow::handleCell(int row, int col) {
    if (selectedGame.id == "numerical") {
        if (!numEngine || numEngine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
        const auto &p = numEngine->get_current_player();
        if (p.get_type() != bgf::PlayerType::HUMAN) return;

        int id = p.get_symbol();
        QString allowed = (id == 1) ? "1, 3, 5, 7, 9" : "2, 4, 6, 8";
        bool ok = false;
        int num = QInputDialog::getInt(this, "Numerical XO",
            QString("%1 — Enter number (%2):").arg(QString::fromStdString(p.get_name()), allowed),
            (id == 1 ? 1 : 2), 1, 9, 1, &ok);
        if (!ok) return;

        bool accepted = numEngine->submit_move(bgf::Move<int>(row, col, num));
        refreshBoard();
        if (accepted) runComputerTurn();
        return;
    }

    if (!engine || engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
    const auto &p = engine->get_current_player();
    if (p.get_type() != bgf::PlayerType::HUMAN) return;

    bool accepted = false;
    if (selectedGame.id == "connect4") {
        accepted = engine->submit_move(bgf::Move<char>(0, col, p.get_symbol()));
    } else if (isFourByFour()) {
        char value = board->get_cell(row, col);
        if (!selectedOrigin) {
            if (value == p.get_symbol()) {
                selectedOrigin = std::make_pair(row, col);
                turnLabel->setText("Select an adjacent empty cell");
            }
        } else {
            auto [fr, fc] = *selectedOrigin;
            if (row == fr && col == fc) selectedOrigin.reset();
            else {
                accepted = engine->submit_move(bgf::Move<char>(row, col, p.get_symbol(), fr, fc));
                if (accepted) selectedOrigin.reset();
                else if (value == p.get_symbol()) selectedOrigin = std::make_pair(row, col);
            }
        }
    } else if (selectedGame.id == "word") {
        bool ok = false;
        QString text = QInputDialog::getText(this, "Word XO",
            QString("%1 — Enter a letter (A-Z):").arg(QString::fromStdString(p.get_name())),
            QLineEdit::Normal, "", &ok).trimmed().toUpper();
        if (!ok || text.size() != 1 || !text.at(0).isLetter()) return;
        accepted = engine->submit_move(bgf::Move<char>(row, col, text.at(0).toLatin1()));
    } else {
        accepted = engine->submit_move(bgf::Move<char>(row, col, p.get_symbol()));
    }

    refreshBoard();
    if (accepted) runComputerTurn();
}

void MainWindow::runComputerTurn() {
    if (selectedGame.id == "numerical") {
        if (!numEngine || numEngine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
        if (numEngine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
            turnLabel->setText(QString::fromStdString(numEngine->get_current_player().get_name()) + QString(" is thinking…"));
            QMetaObject::invokeMethod(this, [this] {
                if (numEngine && numEngine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                    numEngine->step_ai();
                    refreshBoard();
                    runComputerTurn();
                }
            }, Qt::QueuedConnection);
        }
        refreshBoard();
        return;
    }

    if (!engine || engine->get_status() != bgf::GameStatus::IN_PROGRESS) return;
    if (engine->get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        turnLabel->setText(QString::fromStdString(engine->get_current_player().get_name()) + QString(" is thinking…"));
        QMetaObject::invokeMethod(this, [this] {
            if (engine && engine->get_status() == bgf::GameStatus::IN_PROGRESS) {
                engine->step_ai();
                refreshBoard();
                runComputerTurn();
            }
        }, Qt::QueuedConnection);
    }
    refreshBoard();
}

void MainWindow::updateStatus() {
    if (selectedGame.id == "numerical") {
        if (!numEngine) return;
        auto status = numEngine->get_status();
        if (status == bgf::GameStatus::IN_PROGRESS) {
            int id = numEngine->get_current_player().get_symbol();
            turnLabel->setText(QString("%1's turn  ·  %2")
                .arg(QString::fromStdString(numEngine->get_current_player().get_name()))
                .arg(id == 1 ? "Odd (1,3,5,7,9)" : "Even (2,4,6,8)"));
        } else {
            turnLabel->setText(QString::fromStdString(numEngine->get_status_message()));
            for (auto &row : cells) for (auto *b : row) b->setEnabled(false);
            QMessageBox::information(this, "Game Over", QString::fromStdString(numEngine->get_status_message()));
        }
        return;
    }

    if (!engine) return;
    auto status = engine->get_status();
    if (status == bgf::GameStatus::IN_PROGRESS) {
        turnLabel->setText(QString("%1's turn  ·  %2")
            .arg(QString::fromStdString(engine->get_current_player().get_name()))
            .arg(QChar::fromLatin1(engine->get_current_player().get_symbol())));
    } else {
        turnLabel->setText(QString::fromStdString(engine->get_status_message()));
        for (auto &row : cells) for (auto *b : row) b->setEnabled(false);
        QMessageBox::information(this, "Game Over", QString::fromStdString(engine->get_status_message()));
    }
}