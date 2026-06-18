#ifndef JRPG_STYLE_H
#define JRPG_STYLE_H

static const char* const JRPG_STYLE = R"(
QWidget{background-color:#101828;color:#f0e8d0;font-family:"Courier New","SimSun",monospace;font-size:26px;}
QLabel{color:#f0e8d0;background:transparent;}
QPushButton{background-color:#182840;border-top:2px solid #4870b0;border-left:2px solid #4870b0;border-right:2px solid #182848;border-bottom:2px solid #182848;border-radius:0px;padding:10px 18px;color:#f0e8d0;font-size:26px;font-family:"Courier New","SimSun",monospace;min-height:40px;}
QPushButton:hover{background-color:#284878;border-top-color:#68a0e0;border-left-color:#68a0e0;}
QPushButton:pressed{background-color:#102038;border-top-color:#182848;border-left-color:#182848;border-right-color:#4870b0;border-bottom-color:#4870b0;}
QPushButton:disabled{background-color:#101828;color:#485870;border-color:#283850;}
QTextEdit{background-color:#0c1420;border-top:2px solid #304878;border-left:2px solid #304878;border-right:2px solid #102030;border-bottom:2px solid #102030;border-radius:0px;padding:12px;color:#f0e8d0;font-size:26px;font-family:"Courier New","SimSun",monospace;selection-background-color:#3858a0;}
QProgressBar{border-top:2px solid #102030;border-left:2px solid #102030;border-right:2px solid #304878;border-bottom:2px solid #304878;border-radius:0px;text-align:center;background-color:#080c18;font-size:23px;color:#f0e8d0;min-height:32px;}
QProgressBar::chunk{background-color:#389838;}
QListWidget{background-color:#0c1420;border-top:2px solid #304878;border-left:2px solid #304878;border-right:2px solid #102030;border-bottom:2px solid #102030;border-radius:0px;color:#f0e8d0;font-size:25px;outline:none;}
QListWidget::item:hover{background-color:#284878;}
QListWidget::item:selected{background-color:#3860b0;color:#ffffff;}
QComboBox{background-color:#182840;border-top:2px solid #4870b0;border-left:2px solid #4870b0;border-right:2px solid #182848;border-bottom:2px solid #182848;border-radius:0px;padding:8px 14px;color:#f0e8d0;font-size:25px;}
QComboBox:hover{background-color:#284878;}
QComboBox QAbstractItemView{background-color:#101828;border:2px solid #4870b0;color:#f0e8d0;font-size:25px;selection-background-color:#3860b0;}
QLineEdit{background-color:#0c1420;border-top:2px solid #102030;border-left:2px solid #102030;border-right:2px solid #304878;border-bottom:2px solid #304878;border-radius:0px;padding:10px 14px;color:#f0e8d0;font-size:26px;}
QScrollBar:vertical{background:#101828;width:16px;border:1px solid #304878;}
QScrollBar::handle:vertical{background:#3860b0;min-height:28px;}
QScrollBar::handle:vertical:hover{background:#4880d0;}
QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0px;}
QScrollBar:horizontal{background:#101828;height:16px;border:1px solid #304878;}
QScrollBar::handle:horizontal{background:#3860b0;min-width:28px;}
QScrollBar::add-line:horizontal,QScrollBar::sub-line:horizontal{width:0px;}
)";

#endif
