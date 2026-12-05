# شروع از اینجا

نام برنامه **Qanat** است، نسخه‌ی **1.1.0.0**. هر قدم را که تمام کردی برو سراغ بعدی. هر جا خطا دیدی، همان خروجی را برای من بفرست.

---

## قدم ۱: آپلود روی ریپوی خصوصی

**هر بار که زیپ جدید گرفتی** همین قدم را تکرار کن. اسکریپت خودش می‌فهمد گیت‌هاب چه دارد و فقط **تفاوت‌ها** را می‌فرستد (حتی اگر زیپ را در پوشه‌ی تازه باز کرده باشی).

**۱.۱** زیپ را در یک پوشه‌ی **خالی و تازه** اکسترکت کن. مثلاً کلیک راست ← Extract All ← مسیر: `C:\Users\SOLITEK\Downloads\Qanat-new`. مسیر پروژه می‌شود `C:\Users\SOLITEK\Downloads\Qanat-new\Qanat`.

**۱.۲** Git Bash را باز کن و این دو خط را بزن (خط اول `cd` است؛ آدرس را بدون `cd` نزن):

```bash
cd "/c/Users/SOLITEK/Downloads/Qanat-new/Qanat"
bash tools/first_upload.sh https://ahoracapzy@github.com/ahoracapzy/qanat.git "Update"
```

اسکریپت پنج کار می‌کند: پروژه را چک می‌کند (اگر مشکلی باشد همان‌جا می‌ایستد و چیزی آپلود نمی‌شود)، با گیت‌هاب هم‌تراز می‌شود، یک commit می‌سازد و push می‌کند. اگر `Python was not found` گفت، پایتون را از python.org نصب کن (تیک Add to PATH را بزن) و Git Bash را ببند و دوباره باز کن. آخرش باید بنویسد `Done. ... files are on GitHub.` این push هیچ ران گیت‌هاب راه نمی‌اندازد (`[skip ci]`).

---

## قدم ۲: کلید آپدیت (۲ دقیقه، یک بار)

**کلید چیست؟** برنامه فقط آپدیتی را قبول می‌کند که با «کلید خصوصی» تو امضا شده باشد، تا کسی نتواند آپدیت جعلی برای کاربرانت بفرستد. این کلید یک فایل کوچک به اسم `update_private.key` است که فقط روی کامپیوتر تو می‌ماند. «کلید عمومی» جفتش هم باید داخل برنامه باشد. چون هنوز هیچ کاربری Qanat را نصب نکرده، همین الان یک جفت کلید **تازه** می‌سازیم (لازم نیست دنبال فایل قدیمی بگردی). در Git Bash، داخل پوشه‌ی پروژه:

```bash
cd "/c/Users/SOLITEK/Downloads/Qanat-new/Qanat"
python tools/update_server/release_tool.py keygen
python tools/set_update_key.py
python tools/preflight.py
```

- دستور اول فایل `update_private.key` را **داخل همین پوشه** می‌سازد.
- دستور دوم کلید عمومی‌اش را داخل برنامه می‌گذارد.
- دستور سوم باید بنویسد `update_private.key matches the public key built into the app`.

بعد تغییر را آپلود کن (فقط تفاوت را می‌فرستد):

```bash
bash tools/first_upload.sh https://ahoracapzy@github.com/ahoracapzy/qanat.git "Set update signing key"
```

**این پوشه را نگه دار** و ساخت آپدیت‌ها (قدم ۵) را از همین پوشه انجام بده، چون فایل کلید همین‌جاست. اگر بعداً زیپ جدیدی باز کردی، فایل `update_private.key` را هم به پوشه‌ی جدید ببر.

**مهم: از فایل `update_private.key` یک نسخه‌ی پشتیبان بگیر** (فلش، رمزنگار پسورد، جای امن). اگر گم شود، برنامه‌های نصب‌شده دیگر هیچ آپدیتی را قبول نمی‌کنند. این فایل هرگز روی گیت‌هاب نمی‌رود (هم `.gitignore` و هم اسکریپت آپلود جلویش را می‌گیرند). اگر یک روز فایل قدیمی را پیدا کردی، همان را هم می‌شود استفاده کرد، ولی لازم نیست.

---

## قدم ۳: سرور آپدیت روی VPS (یک بار، با PuTTY)

آپدیت‌ها از VPS خودت می‌آیند و به گیت‌هاب وابسته نیستند.

**دامنه:** رکورد `updates` در Cloudflare را دیدم: به `31.210.36.37` اشاره می‌کند و روی «DNS only» (ابر خاکستری) است. همین درست است و **لازم نیست دوباره بسازی**. (مثلث نارنجی کنارش فقط هشدار همیشگی Cloudflare است که IP سرور دیده می‌شود.)

**نکته‌ی مهم:** این سرور پروژه‌های دیگرت را هم دارد و دامنه‌ی `updates` از قبل کار می‌کند. پس **اسکریپت نصب را کورکورانه اجرا نکن**. اول فقط نگاه کن (این دستورها چیزی را تغییر نمی‌دهند). در PuTTY بزن و خروجی را برای من بفرست:

```bash
nginx -T 2>/dev/null | grep -B2 -A14 "server_name.*updates.nettfreedaily.xyz"
ls -la /var/www /var/www/updates 2>&1 | head -30
```

بر اساس خروجی، یکی از این دو حالت پیش می‌آید و من دقیقاً می‌گویم چه بزنی:

- **دامنه از قبل توسط nginx سرو می‌شود** (احتمال زیاد): فقط یک پوشه‌ی `qanat` کنار بقیه می‌سازیم و فایل‌ها را همان‌جا آپلود می‌کنیم. چیز دیگری دست نمی‌خورد.
- **دامنه هنوز توسط nginx سرو نمی‌شود:** اسکریپت `tools/update_server/setup_vps.sh` را اجرا می‌کنیم. این اسکریپت خودش متوقف می‌شود اگر پورت ۸۰/۴۴۳ دست برنامه‌ی دیگری باشد یا دامنه از قبل تنظیم شده باشد.

---

## قدم ۴: عمومی کردن و ساخت نسخه

ریلیز را **بعد از Public کردن** بزن: در ریپوی عمومی ران‌ها رایگان و بی‌سقف‌اند، ولی در ریپوی خصوصی از سهمیه‌ی ماهانه کم می‌شود و ساخت ویندوز آن را زود تمام می‌کند.

**۴.۱ چک کلید.** قدم ۲ را انجام داده‌ای و `python tools/preflight.py` گفته `matches`. اگر نه، برگرد به قدم ۲ و هیچ بیلدی نزن.

**۴.۲ Public کردن.** ریپو ← Settings ← پایین صفحه، Danger Zone ← Change visibility ← Make public.

**۴.۳ تنظیمات صفحه‌ی ریپو (برای پیدا شدن در گوگل و گیت‌هاب).** ریپو ← چرخ‌دنده‌ی کنار About:

- **Description** (دقیقاً این):
  `Free open-source VPN client for Windows & Linux. Sets up a VPN on your own server (VPS) over SSH. AmneziaWG, XRay, DPI bypass, self-healing connection.`
- **Website:** `https://ahoracapzy.github.io/qanat/`
- **Topics** (هر کدام را جدا اضافه کن): `vpn` `vpn-client` `self-hosted` `selfhosted` `wireguard` `amneziawg` `xray` `vless` `reality` `openvpn` `censorship-circumvention` `anti-censorship` `dpi` `split-tunneling` `kill-switch` `privacy` `windows` `linux` `qt` `open-source`
- **Social preview:** Settings ← General ← Social preview ← آپلود `brand/assets/social-preview.png`.
- **سایت:** Settings ← Pages ← Source: **GitHub Actions**، بعد Actions ← Website ← **Run workflow** (یک ران کوچک).

**۴.۴ ساخت نسخه (تنها ران سنگین).** تگ باید دقیقاً `v` و **چهار عدد** باشد، وگرنه workflow در چند ثانیه با پیام روشن متوقف می‌شود و ران سنگین هدر نمی‌رود. در Git Bash داخل پوشه‌ی پروژه:

```bash
git commit --allow-empty -m "Release 1.1.0.0"
git tag v1.1.0.0
git push origin main v1.1.0.0
```

هیچ Secret یا Variable‌ای لازم نیست؛ کلید و آدرس آپدیت داخل کد هستند. وقتی تمام شد (چند ده دقیقه)، فایل‌ها در Releases ظاهر می‌شوند. اگر قرمز شد، متن خطا را برای من بفرست و دوباره تگ نزن.

---

## قدم ۵: انتشار آپدیت روی VPS

**۴.۱** سه فایل را از صفحه‌ی Release در یک پوشه بریز: `Qanat_1.1.0.0_windows_x64.exe`، `Qanat_1.1.0.0_windows_x64.msi` و `Qanat_1.1.0.0_linux_x64.run`.

**۴.۲** فایل `notes.json` بساز (متنی که کاربر در پنجره‌ی آپدیت می‌بیند):

```json
{
  "description": "Qanat: smarter, faster, repairs itself on blocked networks.",
  "tags": ["new"],
  "new_features": ["Repairs a stalled connection and switches protocol", "Live speed and data used"],
  "improvements": ["Updates come from your own server"],
  "bug_fixes": ["The app version now matches the release"]
}
```

**۴.۳** ساخت فایل امضاشده (در پوشه‌ای که فایل‌ها هستند):

```bash
python tools/update_server/release_tool.py publish --version 1.1.0.0 \
  --files-url https://updates.nettfreedaily.xyz/qanat/files \
  --windows Qanat_1.1.0.0_windows_x64.exe --linux Qanat_1.1.0.0_linux_x64.run \
  --notes notes.json
```

**۴.۴** آپلود به VPS (فایل‌ها اول، `manifest.json` آخر):

```bash
PUBLIC_KEY=$(python tools/update_server/release_tool.py pubkey) \
BASE_URL=https://updates.nettfreedaily.xyz/qanat \
bash tools/update_server/deploy.sh dist root@VPS_IP /var/www/updates/qanat
```

آخرش باید بنویسد `The server returns the new manifest.`

---

## قدم ۶: تست روی ویندوز

**تست برنامه:**

1. نصب و باز کردن. باید سریع باز شود.
2. وصل شو. پنل «Download / Upload / Connected» زیر دکمه‌ی اتصال باید ظاهر شود و سرعت‌ها عوض شوند. (با XRay فقط زمان نشان داده می‌شود، چون XRay شمارنده ندارد. طبیعی است.)
3. Settings ← Connection: دو کلید «Auto-repair connection» و «Switch protocol automatically» باید باشند.
4. About ← Check for updates: باید بگوید آپدیتی نیست.

**تست زنجیره‌ی آپدیت (بدون بیلد اضافه).** برنامه فقط وقتی آپدیت می‌دهد که نسخه‌ی مانیفست بزرگ‌تر از نسخه‌ی نصب‌شده باشد. همان نصب‌کننده را با شماره‌ی بالاتر منتشر کن:

```bash
python tools/update_server/release_tool.py publish --version 1.1.0.1 \
  --files-url https://updates.nettfreedaily.xyz/qanat/files \
  --windows Qanat_1.1.0.0_windows_x64.exe --notes notes.json
PUBLIC_KEY=$(python tools/update_server/release_tool.py pubkey) \
bash tools/update_server/deploy.sh dist root@VPS_IP /var/www/updates/qanat
```

بعد در برنامه About ← Check for updates بزن: باید 1.1.0.1 را نشان بدهد، دانلود کند، هش را چک کند و نصب کند. **بعد از تست** مانیفست واقعی را دوباره با ۴.۳ و ۴.۴ منتشر کن، وگرنه همه‌ی کاربران همین آپدیت آزمایشی را می‌بینند.

**تست قابلیت تعمیر خودکار** (فقط اگر روی سرورت علاوه بر AmneziaWG یک پروتکل دیگر مثل XRay هم نصب است). به AmneziaWG وصل شو، بعد در PuTTY ترافیک ورودی همان پورت را ببُر (شماره‌ی پورت را از تنظیمات سرور در برنامه ببین):

```bash
iptables -I INPUT -p udp --dport PORT -j DROP
```

بعد از حدود ۳۰ تا ۴۰ ثانیه باید «Reconnecting...» و بعد «Switching to XRay...» بیاید و اینترنت دوباره کار کند. برای برگرداندن:

```bash
iptables -D INPUT -p udp --dport PORT -j DROP
```

---

## چیزهایی که هنوز نمی‌توانم تضمین کنم

- روی ویندوز و سرور واقعی اجرا نشده. منطق تصمیم‌گیری (۴۷ سناریو) و کد با Qt 6.10 واقعی تست شده، ولی «شمارنده‌ی ترافیک واقعاً هر ثانیه از سرویس ویندوز می‌آید» را فقط تست قدم ۶ ثابت می‌کند.
- اسکریپت `setup_vps.sh` را روی سرور واقعی نتوانستم اجرا کنم. منطق حفاظتی‌اش (رد کردن پورت اشغال، ورودی بد) تست شده، نصب nginx و certbot نه.
- عکس‌های README از **کد واقعی رابط برنامه** ساخته شده‌اند (با داده‌ی نمونه و بدون پنجره‌ی ویندوز)، نه عکس‌برداری از برنامه‌ی نصب‌شده. دستور بازسازی: `tools/screenshots/README.md`.
- ترجمه‌های README و متن‌های جدید برنامه را خودم نوشته‌ام. برای فارسی، روسی، عربی و چینی مطمئنم، ولی اردو، هندی، برمه‌ای، تایلندی و کره‌ای را یک نفر بومی باید بخواند.
- ترجمه‌ی ترکی وجود ندارد (فایل ترجمه‌ی ترکی در پروژه نیست).
- این‌ها را هنوز اضافه نکرده‌ام (برای آپدیت‌های بعدی): وارد کردن لیست سایت‌های split tunneling از لینک، صفحه‌ی سلامت سرور، پینگ سرورها.
