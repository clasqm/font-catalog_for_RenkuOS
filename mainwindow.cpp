// mainwindow.cpp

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

#include "mainwindow.h"

#include <QApplication>
#include <QDir>
#include <QDialog>
#include <QFile>
#include <QSettings>
#include <QTextDocument>
#include <QTextBrowser>
#include <QVBoxLayout>
#include <QPrinter>
#include <QPrintDialog>
#include <QFontDatabase>
#include <QMessageBox>
#include <QPixmap>
#include <QTimer>
#include <QEventLoop>

#include <Path.h>
#include <FindDirectory.h>

static QString settingsFilePath()
{
  // /boot/home/config/settings/fontcatalog.conf
  BPath path;
  if (find_directory(B_USER_SETTINGS_DIRECTORY, &path, true) == B_OK)
  {
    path.Append("fontcatalog.conf");
    return QString::fromUtf8(path.Path());
  }
  return QDir::homePath() + "/config/settings/fontcatalog.conf";
}

// The constructor
MainWindow::MainWindow(QWidget *parent):QMainWindow(parent)
{
  ui.setupUi(this);
  loadSettings();

  connect(ui.printButton,SIGNAL(clicked()),this,SLOT(onPrintCatalog()));
  connect(ui.refreshButton,SIGNAL(clicked()),this,SLOT(getFonts()));
  connect(ui.aboutButton,SIGNAL(clicked()),this,SLOT(onAbout()));
  connect(ui.helpButton,SIGNAL(clicked()),this,SLOT(onHelp()));
  
  QTimer::singleShot(100, this, SLOT(getFonts()));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
  saveSettings();
  event->accept();
}

void MainWindow::loadSettings()
{
  QSettings settings(settingsFilePath(), QSettings::IniFormat);

  settings.beginGroup("window");
  if (settings.contains("width") && settings.contains("height"))
    resize(settings.value("width").toInt(), settings.value("height").toInt());
  if (settings.contains("x") && settings.contains("y"))
    move(settings.value("x").toInt(), settings.value("y").toInt());
  settings.endGroup();

  settings.beginGroup("font");
  if (settings.contains("sampleText"))
    ui.lineEdit->setText(settings.value("sampleText").toString());
  if (settings.contains("size"))
    ui.spinBox->setValue(settings.value("size").toInt());
  settings.endGroup();
}

void MainWindow::saveSettings()
{
  QSettings settings(settingsFilePath(), QSettings::IniFormat);

  settings.beginGroup("window");
  settings.setValue("x", x());
  settings.setValue("y", y());
  settings.setValue("width", width());
  settings.setValue("height", height());
  settings.endGroup();

  settings.beginGroup("font");
  settings.setValue("sampleText", ui.lineEdit->text());
  settings.setValue("size", ui.spinBox->value());
  settings.endGroup();

  settings.sync();
}

void MainWindow::onPrintCatalog()
{
  QTextDocument *document=ui.textEdit->document();
  QPrinter printer;

  printer.setPageMargins(QMarginsF(0.5, 0.5, 0.5, 1.0), QPageLayout::Inch);

  if(!document->isEmpty())
  {
    QPrintDialog *dlg = new QPrintDialog(&printer, this);
    if(dlg->exec()==QDialog::Accepted)
    {
      document->print(&printer);
    }
    delete dlg;
  }
}

void MainWindow::getFonts()
{
  QFontDatabase database;
  QStringList myFamilies = database.families(QFontDatabase::Any);
  QStringList myStyles;
  
  QStringList familyList, styleList; 
     
  // Find the fonts installed
  for(int loop3=0; loop3 < myFamilies.size(); loop3++)
  {
      familyList.append(myFamilies[loop3]);
      
      QString commaString;
      QStringList fontStyles = database.styles(myFamilies[loop3]); 
      for(int loop3a=0; loop3a < fontStyles.size(); loop3a++)
      {
          commaString += fontStyles[loop3a]+",";
      }
      if(commaString.endsWith(',', Qt::CaseSensitive))
          commaString = commaString.left(commaString.length()-1);
      
      styleList.append(commaString);
  }

    // Show font descriptions and samples
    // ----------------------------------  
    // Get default font of textEdit
    QFont defaultFont = ui.textEdit->currentFont();
    defaultFont.setPointSize(ui.spinBox->value());
    ui.textEdit->clear();

    for(int showfonts=0; showfonts < familyList.size(); showfonts++)
    {
       ui.textEdit->append(familyList[showfonts]+"  "); // default font, new paragraph

       // Try to set the font before inserting plain text
       QFont ff(familyList[showfonts], ui.spinBox->value());
       ui.textEdit->setCurrentFont(ff);
       // This inserts right after the above "append"
       ui.textEdit->insertPlainText("  "+ui.lineEdit->text());
       // Set textEdit font back to original font for next line
       ui.textEdit->setCurrentFont(defaultFont);
       
       QApplication::processEvents(QEventLoop::AllEvents); // GUI antifreeze, and makes modeless dialog visible
    }
}

void MainWindow::onHelp()
{
  QString text;
  QFile file(":/manual.md");
  if (file.open(QIODevice::ReadOnly | QIODevice::Text))
  {
    text = QString::fromUtf8(file.readAll());
  }
  else
  {
    text = "The manual could not be loaded.";
  }

  QDialog dlg(this);
  dlg.setWindowTitle("Font Catalog Help");
  QVBoxLayout *layout = new QVBoxLayout(&dlg);
  QTextBrowser *browser = new QTextBrowser(&dlg);
  browser->setOpenExternalLinks(false);
  browser->setMarkdown(text);
  layout->addWidget(browser);
  dlg.resize(600, 500);
  dlg.exec();
}

void MainWindow::onAbout()
{
  QString msgString;
  
  QPixmap pixmap;
  pixmap.load(":/icons/icons/font_64X64.png");
  msgString="Font Catalog\n";
  msgString+="Copyright (c) 2016  Allen Fairfield\n";
  msgString+="albie.fine@verizon.net\n";
  msgString+="\n";
  msgString+="This program is free software; you can redistribute it and/or modify ";
  msgString+="it under the terms of the GNU General Public License as published by ";
  msgString+="the Free Software Foundation; either version 3 of the License, or ";
  msgString+="(at your option) any later version.\n";
  msgString+="\n";
  msgString+="This program is distributed in the hope that it will be useful, ";
  msgString+="but WITHOUT ANY WARRANTY; without even the implied warranty of ";
  msgString+="MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. ";
  msgString+="See the GNU General Public License for more details. ";
  msgString+="\n\n";
  msgString+="You should have received a copy of the GNU General Public License ";
  msgString+="along with this program; if not, see <http://www.gnu.org/licenses/>.\n\n";
 
  QMessageBox aboutBox;
  aboutBox.setIconPixmap(pixmap);
  aboutBox.setText(msgString);
  aboutBox.exec();
}
