#pragma once

#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class ArchiveForm : public Form
{
public:
    ArchiveForm()
    {
        InitializeComponent();
    }

    // Добавляет новый заказ в архив вместе с датой/временем
    void AddOrderToArchive(String^ order)
    {
        // Создаём элемент с текстом заказа
        ListViewItem^ item = gcnew ListViewItem(order);
        // Вторая колонка — текущая дата и время
        item->SubItems->Add(DateTime::Now.ToString("yyyy-MM-dd HH:mm"));
        archiveListView->Items->Add(item);
    }

protected:
    ~ArchiveForm()
    {
        if (components)
            delete components;
    }

private:
    ListView^ archiveListView;
    ColumnHeader^ colOrder;
    ColumnHeader^ colDate;
    System::ComponentModel::Container^ components;

    void InitializeComponent()
    {
        this->components = gcnew System::ComponentModel::Container();

        // Настройки формы
        this->Text = "Архив заказов";
        this->Size = Drawing::Size(500, 400);
        this->StartPosition = FormStartPosition::CenterScreen;

        // Создаём ListView
        archiveListView = gcnew ListView();
        archiveListView->Dock = DockStyle::Fill;
        archiveListView->View = View::Details;
        archiveListView->FullRowSelect = true;
        archiveListView->GridLines = true;

        // Колонки
        colOrder = gcnew ColumnHeader();
        colOrder->Text = "Заказ";
        colOrder->Width = 300;

        colDate = gcnew ColumnHeader();
        colDate->Text = "Дата оформления";
        colDate->Width = 150;

        archiveListView->Columns->AddRange(gcnew array<ColumnHeader^> { colOrder, colDate });

        // Добавляем контрол на форму
        this->Controls->Add(archiveListView);
    }
};
