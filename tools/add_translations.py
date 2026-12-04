#!/usr/bin/env python3
"""Adds the translations for the smart-connection and live-traffic texts to the .ts files.

Safe to run twice: a message that already exists is not added again.
Languages without an entry here keep the English text.
"""
import pathlib
from xml.sax.saxutils import escape

ROOT = pathlib.Path(__file__).resolve().parent.parent
TS_DIR = ROOT / "client" / "translations"

E = {  # context -> list of (English source, {language: translation})
    "TrafficPanel": [
        ("Download", {"fa_IR": "دانلود", "ru_RU": "Загрузка", "ar_EG": "تنزيل", "zh_CN": "下载"}),
        ("Upload", {"fa_IR": "آپلود", "ru_RU": "Отдача", "ar_EG": "رفع", "zh_CN": "上传"}),
        ("Connected", {"fa_IR": "متصل", "ru_RU": "Подключено", "ar_EG": "متصل", "zh_CN": "已连接"}),
        ("Download %1, upload %2, connected %3", {
            "fa_IR": "دانلود %1، آپلود %2، مدت اتصال %3",
            "ru_RU": "Загрузка %1, отдача %2, подключено %3",
            "ar_EG": "تنزيل %1، رفع %2، مدة الاتصال %3",
            "zh_CN": "下载 %1，上传 %2，已连接 %3"}),
    ],
    "PageSettingsConnection": [
        ("Auto-repair connection", {
            "fa_IR": "ترمیم خودکار اتصال", "ru_RU": "Автовосстановление соединения",
            "ar_EG": "الإصلاح التلقائي للاتصال", "zh_CN": "自动修复连接"}),
        ("If the VPN stays connected but no data comes back, reconnect automatically", {
            "fa_IR": "اگر VPN وصل بماند ولی هیچ داده‌ای برنگردد، خودکار دوباره وصل می‌شود",
            "ru_RU": "Если VPN подключён, но данные не приходят, переподключаться автоматически",
            "ar_EG": "إذا بقي الـ VPN متصلاً ولم تصل أي بيانات، أعد الاتصال تلقائياً",
            "zh_CN": "如果 VPN 保持连接但没有数据返回，则自动重新连接"}),
        ("Switch protocol automatically", {
            "fa_IR": "تغییر خودکار پروتکل", "ru_RU": "Автоматически менять протокол",
            "ar_EG": "تبديل البروتوكول تلقائياً", "zh_CN": "自动切换协议"}),
        ("If reconnecting does not help, try another protocol installed on your server", {
            "fa_IR": "اگر اتصال دوباره جواب نداد، پروتکل دیگری را که روی سرور شما نصب است امتحان می‌کند",
            "ru_RU": "Если переподключение не помогает, пробовать другой протокол, установленный на сервере",
            "ar_EG": "إذا لم تنجح إعادة الاتصال، جرّب بروتوكولاً آخر مثبتاً على خادمك",
            "zh_CN": "如果重新连接无效，则尝试服务器上安装的其他协议"}),
    ],
    "SmartConnectController": [
        ("The connection stopped passing data. Reconnecting...", {
            "fa_IR": "اتصال دیگر داده‌ای عبور نمی‌دهد. در حال اتصال دوباره...",
            "ru_RU": "Соединение перестало передавать данные. Переподключение...",
            "ar_EG": "توقف الاتصال عن تمرير البيانات. جارٍ إعادة الاتصال...",
            "zh_CN": "连接已停止传输数据。正在重新连接..."}),
        ("The connection is not passing data. Try another protocol.", {
            "fa_IR": "اتصال داده‌ای عبور نمی‌دهد. پروتکل دیگری را امتحان کنید.",
            "ru_RU": "Соединение не передаёт данные. Попробуйте другой протокол.",
            "ar_EG": "الاتصال لا يمرّر البيانات. جرّب بروتوكولاً آخر.",
            "zh_CN": "连接没有传输数据。请尝试其他协议。"}),
        ("The connection is not passing data, and this server has no other protocol to try.", {
            "fa_IR": "اتصال داده‌ای عبور نمی‌دهد و این سرور پروتکل دیگری برای امتحان ندارد.",
            "ru_RU": "Соединение не передаёт данные, а на этом сервере нет другого протокола.",
            "ar_EG": "الاتصال لا يمرّر البيانات، وليس لدى هذا الخادم بروتوكول آخر لتجربته.",
            "zh_CN": "连接没有传输数据，且此服务器没有其他可尝试的协议。"}),
        ("This protocol is not working here. Switching to %1...", {
            "fa_IR": "این پروتکل اینجا کار نمی‌کند. در حال تغییر به %1...",
            "ru_RU": "Этот протокол здесь не работает. Переключение на %1...",
            "ar_EG": "هذا البروتوكول لا يعمل هنا. جارٍ التبديل إلى %1...",
            "zh_CN": "此协议在这里无法使用。正在切换到 %1..."}),
        ("Connected with %1. It is now the default protocol for this server.", {
            "fa_IR": "با %1 وصل شد. این پروتکل اکنون پروتکل پیش‌فرض این سرور است.",
            "ru_RU": "Подключено через %1. Теперь это протокол по умолчанию для этого сервера.",
            "ar_EG": "تم الاتصال عبر %1. أصبح الآن البروتوكول الافتراضي لهذا الخادم.",
            "zh_CN": "已通过 %1 连接。它现在是此服务器的默认协议。"}),
    ],
}


def message(source, translation):
    return ("    <message>\n        <source>%s</source>\n        <translation>%s</translation>\n    </message>\n"
            % (escape(source), escape(translation)))


def main():
    added = 0
    for path in sorted(TS_DIR.glob("*.ts")):
        lang = path.stem.split("_", 1)[1]
        text = path.read_text(encoding="utf-8")
        original = text
        for context, items in E.items():
            new = [(s, tr[lang]) for s, tr in items if lang in tr and f"<source>{escape(s)}</source>" not in
                   _context_block(text, context)]
            if not new:
                continue
            block = "".join(message(s, t) for s, t in new)
            marker = f"<name>{context}</name>"
            if marker in text:
                start = text.index(marker)
                end = text.index("</context>", start)
                text = text[:end] + block + text[end:]
            else:
                text = text.replace("</TS>", f"<context>\n    <name>{context}</name>\n{block}</context>\n</TS>")
            added += len(new)
        if text != original:
            path.write_text(text, encoding="utf-8")
    print(f"Added {added} translated messages.")


def _context_block(text, context):
    marker = f"<name>{context}</name>"
    if marker not in text:
        return ""
    start = text.index(marker)
    return text[start:text.index("</context>", start)]


if __name__ == "__main__":
    main()
