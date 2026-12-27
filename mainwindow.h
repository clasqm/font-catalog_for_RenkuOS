// mainwindow.h

/*
Font Catalog
Copyright (c) 2016  Allen Fairfield
albie.fine@verizon.net

This program is free software; you can redistribute it and/or modify 
it under the terms of the GNU General Public License as published by 
the Free Software Foundation; either version 3 of the License, or 
(at your option) any later version.

This program is distributed in the hope that it will be useful, 
but WITHOUT ANY WARRANTY; without even the implied warranty of 
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. 
See the GNU General Public License for more details. 
  
You should have received a copy of the GNU General Public License 
along with this program; if not, see <http://www.gnu.org/licenses/>.
*/

#include "mainwindow_ui.h" // file created with uic

class MainWindow:public QMainWindow
{
  Q_OBJECT

public:
  MainWindow(QWidget *parent=0);
public slots:
  void onPrintCatalog();
  void getFonts();
  void onAbout();
protected:
   void closeEvent(QCloseEvent *event); // Re-implemented from MainWindow
private:
  Ui::MainWindow ui;
};

