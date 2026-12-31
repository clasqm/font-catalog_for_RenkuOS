# Font Catalog User's Manual

Font Catalog shows every font installed on your computer. It shows each font name and a sample of how the font looks. You can print the list.

## Starting the program

When you start Font Catalog, it finds all installed fonts. This can take a moment. A "Please wait" picture shows while the program works.

When the list is ready, the main window shows each font name with a sample of that font.

The sample text is "Aa Bb Cc Dd" at size 12 when the program starts.

## The main window

The window has a large text area and a few controls under it.

- **Sample Text**: Type the words you want to see in each font.
- **Font Size**: Choose a size from 10 to 24.
- **Refresh List**: Reload the fonts and show your sample text and font size.
- **Print**: Print the current list.
- **About**: Show program information, including the copyright and license.

## Changing the sample text

1. Type your words in the **Sample Text** box.
2. Click **Refresh List**.

The program shows your words in each font. Each font starts on a new line with its name.

## Changing the font size

1. Choose a size in the **Font Size** box.
2. Click **Refresh List**.

The program shows the list again with the new size.

## Refreshing the font list

Click **Refresh List**. The program looks for installed fonts again and shows the list. Do this also after you install a new font.

## Printing the list

Click **Print**. A print window opens. Choose your printer and click the print button in that window.

If the list is empty, the Print button does nothing.

## Saved settings

Font Catalog saves your settings when you close the window. It saves:

- the window size and position,
- the sample text,
- the font size.

The program reads these settings the next time you start it. The settings file is plain text and has this path:

    /boot/home/config/settings/fontcatalog.conf

If the file does not exist, the program uses the default settings.

## About the program

Click **About** to see the program name, copyright, author email and license. Font Catalog is free software under the GNU General Public License, version 3 or later.
