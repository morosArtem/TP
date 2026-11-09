# TP
Архитектура
```text
TP/
├── CMakeLists.txt
├── src/
│   ├── main.cpp                  // точка входа, wxApp
│   ├── app.h / app.cpp           // wxApp, инициализация
│   │
│   ├── core/                     // бизнес-логика (без GUI)
│   │   ├── models/
│   │   │   ├── Task.h
│   │   │   ├── Transaction.h
│   │   │   ├── Category.h
│   │   │   └── Budget.h
│   │   ├── TaskManager.h/.cpp
│   │   ├── FinanceManager.h/.cpp
│   │   └── Validation.h/.cpp
│   │
│   ├── data/                     // хранение
│   │   ├── IStorage.h            // интерфейс
│   │   ├── JsonStorage.h/.cpp
│   │   └── (позже SqliteStorage)
│   │
│   └── ui/                       // wxWidgets
│       ├── MainFrame.h/.cpp      // главное окно с ноутбуком (вкладки)
│       ├── tasks/
│       │   ├── TasksPanel.h/.cpp
│       │   └── TaskDialog.h/.cpp
│       ├── finance/
│       │   ├── FinancePanel.h/.cpp
│       │   ├── TransactionDialog.h/.cpp
│       │   └── BudgetPanel.h/.cpp
│       └── common/
│           ├── EventBus.h/.cpp   // оповещение между панелями
│           └── Format.h/.cpp     // форматирование дат/валют
├── tests/                        // юнит-тесты для core
│   └── ...
└── resources/
    └── icons/
```
