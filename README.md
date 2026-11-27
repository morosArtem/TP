# TP
Архитектура
```text
TP/
│
├── CMakeLists.txt              // Сборка (A)
├── .gitignore                  // Игнор папки build/ (A)
│
├── src/
│   ├── main.cpp                // wxIMPLEMENT_APP, запуск (A)
│   ├── app.h / app.cpp         // Класс App, создание менеджеров, загрузка JSON (A)
│   │
│   ├── models/                 // Чистые структуры данных (без логики)
│   │   ├── Date.h              // (B)
│   │   ├── Category.h          // (B)
│   │   ├── Budget.h            // (B)
│   │   ├── Transaction.h       // (B)
│   │   └── Task.h              // (A)
│   │
│   ├── core/                   // Бизнес-логика (без wxWidgets)
│   │   ├── Validation.h/.cpp   // (B)
│   │   ├── FinanceManager.h/.cpp // (B)
│   │   └── TaskManager.h/.cpp  // (A)
│   │
│   ├── data/                   // Работа с файлами
│   │   ├── IStorage.h          // (B) Интерфейс хранилища
│   │   └── JsonStorage.h/.cpp  // (B) Реализация JSON
│   │
│   └── ui/                     // Интерфейс wxWidgets
│       ├── MainFrame.h/.cpp    // Главное окно с вкладками (A)
│       │
│       ├── common/             // Общие утилиты UI
│       │   ├── Convert.h       // (B) Мост std <-> wxString, Date <-> wxDateTime
│       │   └── Format.h        // (B) Красивый вывод денег и дат
│       │
│       ├── tasks/              // Интерфейс задач
│       │   ├── TasksPanel.h/.cpp     // (A)
│       │   └── TaskDialog.h/.cpp     // (A)
│       │
│       └── finance/            // Интерфейс финансов
│           ├── FinancePanel.h/.cpp   // (B) Список транзакций
│           ├── TransactionDialog.h/.cpp // (B) Добавление транзакции
│           └── BudgetPanel.h/.cpp    // (B) Бюджеты (опционально)
│
├── tests/                      // Юнит-тесты (если будете делать)
│   ├── CMakeLists.txt
│   ├── test_task_manager.cpp   // (A)
│   └── test_finance_manager.cpp // (B)
│
└── external/                   // Сторонние библиотеки
    └── nlohmann/
        └── json.hpp            // (B) Скачанный файл JSON
