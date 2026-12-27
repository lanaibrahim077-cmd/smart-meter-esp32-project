#pragma once
#include <Arduino.h>

// Halaman login dan dashboard Power Monitor.
// Dibuat dari preview UI; jangan masukkan emulator/fetch mock browser.
const char LOGIN_page[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#05070d">
<title>Masuk · Power Monitor</title>
<style>
:root{--bg:#05070d;--bd:rgba(255,255,255,.09);--t:#eef2f7;--m:#7c8aa0;--g:#34d399;--c:#38bdf8;--r:#f43f5e}
*{box-sizing:border-box;margin:0;padding:0}
body{color:var(--t);font:14px/1.4 -apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,sans-serif;min-height:100vh;display:flex;align-items:center;justify-content:center;padding:20px;
background:radial-gradient(500px 320px at 20% 0%,rgba(56,189,248,.18),transparent 60%),radial-gradient(500px 320px at 90% 100%,rgba(52,211,153,.14),transparent 60%),var(--bg)}
body::before{content:"";position:fixed;inset:0;pointer-events:none;background-image:linear-gradient(rgba(255,255,255,.03) 1px,transparent 1px),linear-gradient(90deg,rgba(255,255,255,.03) 1px,transparent 1px);background-size:32px 32px;-webkit-mask-image:radial-gradient(ellipse at 50% 40%,#000 20%,transparent 70%);mask-image:radial-gradient(ellipse at 50% 40%,#000 20%,transparent 70%)}
.logo{display:flex;justify-content:center;margin-bottom:14px}
.lg{width:92px;height:77px;fill:#eef2f7;filter:drop-shadow(0 0 14px rgba(56,189,248,.45))}
.box{z-index:1;position:relative;width:100%;max-width:350px;padding:28px 24px;border-radius:20px;background:rgba(255,255,255,.04);border:1px solid var(--bd);backdrop-filter:blur(14px);-webkit-backdrop-filter:blur(14px);box-shadow:0 20px 60px -20px rgba(56,189,248,.35)}
h1{font-size:18px;font-weight:700;letter-spacing:3px;text-align:center}
p{color:var(--m);margin:6px 0 22px;text-align:center;font-size:13px}
label{display:block;font-size:11px;color:var(--m);text-transform:uppercase;letter-spacing:1px;margin-bottom:6px}
input{width:100%;padding:12px;border-radius:12px;border:1px solid var(--bd);background:rgba(0,0,0,.35);color:var(--t);font:inherit;outline:none;margin-bottom:14px;transition:border-color .2s,box-shadow .2s}
input:focus{border-color:var(--c);box-shadow:0 0 0 3px rgba(56,189,248,.15)}
.pw{position:relative;margin-bottom:14px}
.pw input{margin-bottom:0;padding-right:46px}
#eye{position:absolute;right:4px;top:0;bottom:0;width:42px;padding:0;background:none;box-shadow:none;color:var(--m);display:flex;align-items:center;justify-content:center;border-radius:12px}
#eye:active{transform:none;color:var(--t)}
button{width:100%;padding:13px;border:0;border-radius:12px;background:linear-gradient(90deg,#34d399,#38bdf8);color:#04130d;font:inherit;font-weight:700;letter-spacing:.5px;cursor:pointer;box-shadow:0 8px 24px -8px rgba(52,211,153,.6)}
button:active{transform:scale(.98)}
button:disabled{opacity:.5}
#msg{min-height:18px;margin-top:12px;font-size:12px;color:var(--r);text-align:center}
</style>
</head>
<body>
<svg width="0" height="0" style="position:absolute" aria-hidden="true"><defs><path id="lgp" fill-rule="evenodd" d="M 656,440 L 651,439 L 626,452 L 625,454 L 621,454 L 619,457 L 616,457 L 613,460 L 610,460 L 607,463 L 596,467 L 588,473 L 585,473 L 582,476 L 567,483 L 537,501 L 507,516 L 503,520 L 456,546 L 455,548 L 452,548 L 450,551 L 446,552 L 426,564 L 425,566 L 411,573 L 352,611 L 346,617 L 335,623 L 297,651 L 257,683 L 252,689 L 236,702 L 209,730 L 191,753 L 178,773 L 178,777 L 175,780 L 175,783 L 172,786 L 172,790 L 169,794 L 165,810 L 166,833 L 168,835 L 169,841 L 176,852 L 186,862 L 207,875 L 211,875 L 223,881 L 229,881 L 235,884 L 243,884 L 251,887 L 313,888 L 341,887 L 350,884 L 364,884 L 374,881 L 384,881 L 390,878 L 401,878 L 406,875 L 415,875 L 421,872 L 429,872 L 435,869 L 446,868 L 448,866 L 456,865 L 462,862 L 469,862 L 474,859 L 480,859 L 484,856 L 491,856 L 495,853 L 501,853 L 506,850 L 522,846 L 524,844 L 541,840 L 553,834 L 558,834 L 571,828 L 579,827 L 580,825 L 617,812 L 636,803 L 642,802 L 667,790 L 671,790 L 674,787 L 678,787 L 681,784 L 685,784 L 699,776 L 696,775 L 694,777 L 687,777 L 665,784 L 663,786 L 657,786 L 652,789 L 642,790 L 637,793 L 621,796 L 616,799 L 610,799 L 592,805 L 584,805 L 579,808 L 572,808 L 565,811 L 556,811 L 550,814 L 537,815 L 531,818 L 522,818 L 519,820 L 506,821 L 498,824 L 482,824 L 473,827 L 456,827 L 440,830 L 375,830 L 363,827 L 353,827 L 347,824 L 340,824 L 336,821 L 331,821 L 328,818 L 325,818 L 312,811 L 301,801 L 295,792 L 289,776 L 289,763 L 291,759 L 292,749 L 300,731 L 301,725 L 304,723 L 304,720 L 307,717 L 311,708 L 331,681 L 380,630 L 440,580 L 448,576 L 466,561 L 481,552 L 506,533 L 528,520 L 544,508 L 548,507 L 553,502 L 567,495 L 569,492 L 572,492 L 579,486 L 596,477 L 615,464 L 623,461 L 625,458 L 628,458 L 631,455 L 635,454 L 636,452 L 640,451 Z M 1420,281 L 1387,259 L 1351,247 L 1314,241 L 1220,241 L 1106,260 L 1006,288 L 920,320 L 926,322 L 995,301 L 1099,279 L 1209,272 L 1248,276 L 1284,289 L 1306,311 L 1309,334 L 1297,365 L 1281,384 L 1211,441 L 1092,501 L 928,555 L 868,580 L 824,615 L 791,669 L 771,631 L 742,605 L 702,589 L 649,583 L 711,555 L 745,530 L 774,496 L 791,460 L 805,488 L 821,505 L 841,517 L 876,525 L 947,520 L 1057,487 L 988,488 L 928,479 L 878,454 L 853,428 L 837,400 L 821,343 L 809,259 L 800,132 L 783,237 L 764,319 L 739,387 L 714,431 L 685,468 L 631,517 L 553,570 L 455,628 L 525,618 L 570,618 L 644,630 L 684,649 L 723,685 L 748,731 L 757,811 L 739,911 L 695,1021 L 615,1174 L 859,847 L 951,743 L 1014,690 L 1083,649 L 1162,615 L 1251,587 L 1214,592 L 1112,620 L 982,671 L 882,730 L 855,752 L 813,799 L 815,784 L 837,735 L 875,685 L 904,659 L 955,627 L 1240,508 L 1347,448 L 1402,401 L 1433,355 L 1439,317 Z"/></defs></svg>
<script>(function(){var d=document.getElementById("lgp").getAttribute("d");var s='<svg xmlns="http://www.w3.org/2000/svg" viewBox="-47 -196 1700 1700"><rect x="-47" y="-196" width="1700" height="1700" rx="320" fill="#05070d"/><path fill="#fff" fill-rule="evenodd" d="'+d+'"/></svg>';var l=document.createElement("link");l.rel="icon";l.href="data:image/svg+xml,"+encodeURIComponent(s);document.head.appendChild(l);})();</script>
<div class="box">
  <div class="logo"><svg class="lg" viewBox="75 42 1455 1223" aria-label="Logo"><use href="#lgp"/></svg></div>
  <h1>POWER MONITOR</h1>
  <p>Masuk untuk melanjutkan</p>
  <form id="f">
    <label for="email">Email</label>
    <input id="email" type="email" autocomplete="username" autocapitalize="none" required>
    <label for="pass">Password</label>
    <div class="pw"><input id="pass" type="password" autocomplete="current-password" required>
    <button type="button" id="eye" aria-label="Tampilkan password"></button></div>
    <button id="btn" type="submit">MASUK</button>
    <div id="msg"></div>
  </form>
</div>
<script>
(function () {
  var OPEN = '<svg viewBox="0 0 24 24" width="20" height="20" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M1 12s4-7 11-7 11 7 11 7-4 7-11 7S1 12 1 12z"/><circle cx="12" cy="12" r="3"/></svg>';
  var SLASH = '<svg viewBox="0 0 24 24" width="20" height="20" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M17.94 17.94A10.9 10.9 0 0 1 12 19C5 19 1 12 1 12a18.5 18.5 0 0 1 5.06-5.94M9.9 4.24A9.1 9.1 0 0 1 12 4c7 0 11 8 11 8a18.5 18.5 0 0 1-2.16 3.19M14.12 14.12a3 3 0 1 1-4.24-4.24"/><path d="M1 1l22 22"/></svg>';
  var eye = document.getElementById('eye'), pw = document.getElementById('pass');
  eye.innerHTML = OPEN;
  eye.addEventListener('click', function () {
    var show = pw.type === 'password';
    pw.type = show ? 'text' : 'password';
    eye.innerHTML = show ? SLASH : OPEN;
    eye.setAttribute('aria-label', show ? 'Sembunyikan password' : 'Tampilkan password');
  });
})();
document.getElementById('f').addEventListener('submit', async function (e) {
  e.preventDefault();
  const btn = document.getElementById('btn'), msg = document.getElementById('msg');
  btn.disabled = true; msg.textContent = '';
  try {
    const r = await fetch('/login', {
      method: 'POST',
      headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
      body: 'email=' + encodeURIComponent(document.getElementById('email').value) +
            '&pass=' + encodeURIComponent(document.getElementById('pass').value)
    });
    if (r.ok) { location.reload(); return; }
    msg.textContent = await r.text();
  } catch (err) { msg.textContent = 'Koneksi gagal.'; }
  btn.disabled = false;
});
</script>
</body>
</html>

)rawliteral";

const char MAIN_page[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#05070d">
<title>Power Monitor</title>
<style>
:root{--bg:#05070d;--bd:rgba(255,255,255,.08);--t:#eef2f7;--m:#7c8aa0;--g:#34d399;--a:#fbbf24;--r:#f43f5e;--o:#fb923c;--c:#38bdf8;--p:#a78bfa}
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent}
html{background:var(--bg)}
body{color:var(--t);font:14px/1.4 -apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,sans-serif;min-height:100vh;
background:radial-gradient(600px 320px at 10% -5%,rgba(56,189,248,.16),transparent 60%),radial-gradient(520px 320px at 100% 8%,rgba(52,211,153,.11),transparent 60%),radial-gradient(520px 420px at 50% 110%,rgba(167,139,250,.10),transparent 60%),var(--bg);background-attachment:fixed}
body::before{content:"";position:fixed;inset:0;pointer-events:none;background-image:linear-gradient(rgba(255,255,255,.025) 1px,transparent 1px),linear-gradient(90deg,rgba(255,255,255,.025) 1px,transparent 1px);background-size:32px 32px;-webkit-mask-image:radial-gradient(ellipse at 50% 0%,#000 25%,transparent 75%);mask-image:radial-gradient(ellipse at 50% 0%,#000 25%,transparent 75%)}
body.trip::after{content:"";position:fixed;inset:0;pointer-events:none;z-index:50;box-shadow:inset 0 0 0 2px rgba(244,63,94,.65),inset 0 0 150px rgba(244,63,94,.25);animation:pulse 1s ease-in-out infinite}
@keyframes pulse{50%{opacity:.3}}
@keyframes shake{0%,100%{transform:translateX(0)}20%{transform:translateX(-6px)}40%{transform:translateX(6px)}60%{transform:translateX(-4px)}80%{transform:translateX(4px)}}
body.shake .wrap{animation:shake .5s}
.wrap{position:relative;max-width:660px;margin:0 auto;padding:16px 14px 70px}
header{display:flex;justify-content:space-between;align-items:center;margin-bottom:16px}
.brand{display:flex;align-items:center;gap:8px}
.mark svg{width:38px;height:32px;fill:#eef2f7;filter:drop-shadow(0 0 8px rgba(56,189,248,.5))}
.brand b{display:block;font-size:13px;letter-spacing:2px;white-space:nowrap}
.right{display:flex;gap:8px;align-items:center}
.pill{display:inline-flex;align-items:center;gap:7px;font-size:11px;font-weight:600;letter-spacing:.5px;padding:4px 9px;border-radius:999px;border:1px solid rgba(52,211,153,.3);background:rgba(52,211,153,.08);color:var(--g)}
.pill i{width:7px;height:7px;border-radius:50%;background:currentColor;box-shadow:0 0 8px currentColor;animation:blink 1.6s infinite}
@keyframes blink{50%{opacity:.35}}
.pill.bad{color:var(--r);border-color:rgba(244,63,94,.4);background:rgba(244,63,94,.1)}
.pill.off{color:var(--m);border-color:var(--bd);background:none}
button{font:inherit;color:inherit;cursor:pointer}
.ghost{background:rgba(255,255,255,.04);border:1px solid var(--bd);border-radius:10px;padding:6px 10px;color:var(--m);font-size:12px}
.ghost.icon{width:36px;height:34px;padding:0;display:flex;align-items:center;justify-content:center}
.alert{display:flex;gap:10px;align-items:center;border:1px solid rgba(244,63,94,.45);background:rgba(244,63,94,.1);color:#fda4af;border-radius:14px;padding:12px 14px;margin-bottom:12px;font-size:13px;font-weight:600}
.alert svg{width:20px;height:20px;flex:none;animation:blink .8s infinite}
.hidden{display:none}
.card{position:relative;background:rgba(255,255,255,.035);border:1px solid var(--bd);border-radius:18px;padding:16px;margin-bottom:12px;backdrop-filter:blur(10px);-webkit-backdrop-filter:blur(10px)}
.l{font-size:10px;color:var(--m);text-transform:uppercase;letter-spacing:1.2px;font-weight:600}
.sub{font-size:11px;color:var(--m)}
.hero{display:flex;flex-direction:column;align-items:center;padding:20px 16px 16px}
.ringwrap{position:relative;width:min(220px,64vw);aspect-ratio:1}
.ring{width:100%;height:100%;display:block}
.ticks{fill:none;stroke:rgba(255,255,255,.18);stroke-width:4;stroke-dasharray:1.5 7.4}
.track{fill:none;stroke:rgba(255,255,255,.06);stroke-width:13}
.prog{fill:none;stroke:currentColor;stroke-width:13;stroke-linecap:round;stroke-dasharray:477.5;stroke-dashoffset:477.5;filter:drop-shadow(0 0 7px currentColor);transition:stroke-dashoffset .8s cubic-bezier(.2,.8,.2,1),color .4s}
.center{position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center;text-align:center}
.pct b{font-size:clamp(36px,11vw,48px);font-weight:700;letter-spacing:-1.5px;font-variant-numeric:tabular-nums}
.pct u{text-decoration:none;font-size:20px;color:var(--m);margin-left:2px}
.center .sub{margin-top:6px;font-variant-numeric:tabular-nums}
.stats{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;width:100%;margin-top:16px}
.stats div{background:rgba(0,0,0,.28);border:1px solid var(--bd);border-radius:12px;padding:10px 8px;text-align:center}
.stats b{display:block;font-size:14px;margin-top:4px;font-variant-numeric:tabular-nums}
.metrics{display:grid;grid-template-columns:1fr 1fr;gap:12px;margin-bottom:12px}
@media(min-width:600px){.metrics{grid-template-columns:repeat(4,1fr)}}
.m{position:relative;overflow:hidden;background:rgba(255,255,255,.035);border:1px solid var(--bd);border-radius:16px;padding:13px 13px 14px;box-shadow:0 10px 30px -18px var(--c)}
.m::before{content:"";position:absolute;left:0;right:0;top:0;height:2px;background:linear-gradient(90deg,transparent,var(--c),transparent)}
.mh{display:flex;justify-content:space-between;align-items:center}
.v{margin-top:8px;display:flex;align-items:baseline;gap:4px}
.v b{font-size:28px;font-weight:700;letter-spacing:-.5px;font-variant-numeric:tabular-nums}
.v u{text-decoration:none;color:var(--c);font-size:12px;font-weight:700}
.tabs{display:flex;gap:6px;margin-bottom:10px}
.tabs button{background:none;border:1px solid transparent;border-radius:9px;padding:6px 12px;color:var(--m);font-size:12px;font-weight:600}
.tabs button.on{border-color:var(--bd);color:var(--t);background:rgba(255,255,255,.06)}
#chart{width:100%;height:170px;display:block}
.row{display:flex;justify-content:space-between;align-items:center}
#relay{font-weight:700;font-size:15px}
.btn{width:100%;margin-top:12px;padding:12px;border:0;border-radius:12px;background:linear-gradient(90deg,#34d399,#38bdf8);color:#04130d;font-weight:700;letter-spacing:.5px}
.btn:active{transform:scale(.98)}
.btn:disabled{background:rgba(255,255,255,.05);color:var(--m);cursor:not-allowed}
.btn.alt{background:rgba(255,255,255,.06);color:var(--t);border:1px solid var(--bd)}
details summary{list-style:none;cursor:pointer;display:flex;justify-content:space-between;align-items:center}
details summary::-webkit-details-marker{display:none}
details summary::after{content:"+";color:var(--m);font-size:20px;line-height:1}
details[open] summary::after{content:"–"}
.body{margin-top:14px}
label{display:block;font-size:11px;color:var(--m);margin:12px 0 6px}
input,select{width:100%;padding:11px 12px;border-radius:12px;border:1px solid var(--bd);background:rgba(0,0,0,.35);color:var(--t);font:inherit;outline:none}
input:focus,select:focus{border-color:var(--c)}
.flex{display:flex;gap:8px}
.chips{display:flex;gap:6px;flex-wrap:wrap}
.chip{background:rgba(255,255,255,.06);border:1px solid var(--bd);border-radius:10px;padding:7px 11px;font-size:12px;font-weight:600;color:var(--t)}
.msg{font-size:12px;margin-top:10px;min-height:16px;color:var(--m)}
.msg:empty{margin:0;min-height:0}
</style>
</head>
<body>
<svg width="0" height="0" style="position:absolute" aria-hidden="true"><defs><path id="lgp" fill-rule="evenodd" d="M 656,440 L 651,439 L 626,452 L 625,454 L 621,454 L 619,457 L 616,457 L 613,460 L 610,460 L 607,463 L 596,467 L 588,473 L 585,473 L 582,476 L 567,483 L 537,501 L 507,516 L 503,520 L 456,546 L 455,548 L 452,548 L 450,551 L 446,552 L 426,564 L 425,566 L 411,573 L 352,611 L 346,617 L 335,623 L 297,651 L 257,683 L 252,689 L 236,702 L 209,730 L 191,753 L 178,773 L 178,777 L 175,780 L 175,783 L 172,786 L 172,790 L 169,794 L 165,810 L 166,833 L 168,835 L 169,841 L 176,852 L 186,862 L 207,875 L 211,875 L 223,881 L 229,881 L 235,884 L 243,884 L 251,887 L 313,888 L 341,887 L 350,884 L 364,884 L 374,881 L 384,881 L 390,878 L 401,878 L 406,875 L 415,875 L 421,872 L 429,872 L 435,869 L 446,868 L 448,866 L 456,865 L 462,862 L 469,862 L 474,859 L 480,859 L 484,856 L 491,856 L 495,853 L 501,853 L 506,850 L 522,846 L 524,844 L 541,840 L 553,834 L 558,834 L 571,828 L 579,827 L 580,825 L 617,812 L 636,803 L 642,802 L 667,790 L 671,790 L 674,787 L 678,787 L 681,784 L 685,784 L 699,776 L 696,775 L 694,777 L 687,777 L 665,784 L 663,786 L 657,786 L 652,789 L 642,790 L 637,793 L 621,796 L 616,799 L 610,799 L 592,805 L 584,805 L 579,808 L 572,808 L 565,811 L 556,811 L 550,814 L 537,815 L 531,818 L 522,818 L 519,820 L 506,821 L 498,824 L 482,824 L 473,827 L 456,827 L 440,830 L 375,830 L 363,827 L 353,827 L 347,824 L 340,824 L 336,821 L 331,821 L 328,818 L 325,818 L 312,811 L 301,801 L 295,792 L 289,776 L 289,763 L 291,759 L 292,749 L 300,731 L 301,725 L 304,723 L 304,720 L 307,717 L 311,708 L 331,681 L 380,630 L 440,580 L 448,576 L 466,561 L 481,552 L 506,533 L 528,520 L 544,508 L 548,507 L 553,502 L 567,495 L 569,492 L 572,492 L 579,486 L 596,477 L 615,464 L 623,461 L 625,458 L 628,458 L 631,455 L 635,454 L 636,452 L 640,451 Z M 1420,281 L 1387,259 L 1351,247 L 1314,241 L 1220,241 L 1106,260 L 1006,288 L 920,320 L 926,322 L 995,301 L 1099,279 L 1209,272 L 1248,276 L 1284,289 L 1306,311 L 1309,334 L 1297,365 L 1281,384 L 1211,441 L 1092,501 L 928,555 L 868,580 L 824,615 L 791,669 L 771,631 L 742,605 L 702,589 L 649,583 L 711,555 L 745,530 L 774,496 L 791,460 L 805,488 L 821,505 L 841,517 L 876,525 L 947,520 L 1057,487 L 988,488 L 928,479 L 878,454 L 853,428 L 837,400 L 821,343 L 809,259 L 800,132 L 783,237 L 764,319 L 739,387 L 714,431 L 685,468 L 631,517 L 553,570 L 455,628 L 525,618 L 570,618 L 644,630 L 684,649 L 723,685 L 748,731 L 757,811 L 739,911 L 695,1021 L 615,1174 L 859,847 L 951,743 L 1014,690 L 1083,649 L 1162,615 L 1251,587 L 1214,592 L 1112,620 L 982,671 L 882,730 L 855,752 L 813,799 L 815,784 L 837,735 L 875,685 L 904,659 L 955,627 L 1240,508 L 1347,448 L 1402,401 L 1433,355 L 1439,317 Z"/></defs></svg>
<script>(function(){var d=document.getElementById("lgp").getAttribute("d");var s='<svg xmlns="http://www.w3.org/2000/svg" viewBox="-47 -196 1700 1700"><rect x="-47" y="-196" width="1700" height="1700" rx="320" fill="#05070d"/><path fill="#fff" fill-rule="evenodd" d="'+d+'"/></svg>';var l=document.createElement("link");l.rel="icon";l.href="data:image/svg+xml,"+encodeURIComponent(s);document.head.appendChild(l);})();</script>
<div class="wrap">

<header>
  <div class="brand">
    <div class="mark"><svg class="lgm" viewBox="75 42 1455 1223" aria-label="Logo"><use href="#lgp"/></svg></div>
    <div><b>POWER MONITOR</b></div>
  </div>
  <div class="right">
    <span class="pill" id="pill"><i></i><span id="pillText">ONLINE</span></span>
    <button class="ghost icon" onclick="logout()" aria-label="Keluar"><svg viewBox="0 0 24 24" width="18" height="18" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M9 21H5a2 2 0 0 1-2-2V5a2 2 0 0 1 2-2h4"/><path d="M16 17l5-5-5-5"/><path d="M21 12H9"/></svg></button>
  </div>
</header>

<div class="alert hidden" id="alert">
  <svg viewBox="0 0 24 24" fill="currentColor"><path d="M12 2 1 21h22zM11 10h2v5h-2zm0 6h2v2h-2z"/></svg>
  <span>BATAS ENERGI TERCAPAI. RELAY TERPUTUS.</span>
</div>

<section class="card hero">
  <div class="ringwrap">
    <svg viewBox="0 0 200 200" class="ring">
      <circle cx="100" cy="100" r="92" class="ticks"/>
      <circle cx="100" cy="100" r="76" class="track"/>
      <circle cx="100" cy="100" r="76" class="prog" id="prog" transform="rotate(-90 100 100)" style="color:#34d399"/>
    </svg>
    <div class="center">
      <div class="pct"><b id="pct">0.0</b><u>%</u></div>
      <div class="l">kuota terpakai</div>
      <div class="sub" id="used">0.000 / 0.500 kWh</div>
    </div>
  </div>
  <div class="stats">
    <div><span class="l">Sisa</span><b id="remKwh">0.500 kWh</b></div>
    <div><span class="l">Sisa waktu</span><b id="remain">-</b></div>
    <div><span class="l">Biaya limit</span><b id="costLimit">Rp 0</b></div>
  </div>
  <div class="sub" id="tarif" style="margin-top:12px"></div>
</section>

<section class="metrics">
  <div class="m" style="--c:#fb923c"><div class="mh"><span class="l">Daya</span></div><div class="v"><b id="power">0</b><u>W</u></div></div>
  <div class="m" style="--c:#34d399"><div class="mh"><span class="l">Energi</span></div><div class="v"><b id="energy">0.000</b><u id="energyUnit">kWh</u></div></div>
  <div class="m" style="--c:#fbbf24"><div class="mh"><span class="l">Tegangan</span></div><div class="v"><b id="voltage">0.0</b><u>V</u></div></div>
  <div class="m" style="--c:#38bdf8"><div class="mh"><span class="l">Arus</span></div><div class="v"><b id="current">0.00</b><u>A</u></div></div>
</section>

<section class="card">
  <div class="tabs" id="tabs">
    <button class="on" data-k="power">Daya</button>
    <button data-k="current">Arus</button>
    <button data-k="voltage">Tegangan</button>
  </div>
  <canvas id="chart"></canvas>
</section>

<section class="card">
  <div class="row"><span class="l">Relay</span><span id="relay">Normal</span></div>
  <button class="btn" id="resetBtn" onclick="doReset()" disabled>RESET</button>
  <div class="msg" id="relayMsg"></div>
</section>

<details class="card">
  <summary><span class="l">Tambah limit</span></summary>
  <div class="body">
    <div class="chips">
      <button class="chip" onclick="chip(5)">+5 Wh</button>
      <button class="chip" onclick="chip(10)">+10 Wh</button>
      <button class="chip" onclick="chip(50)">+50 Wh</button>
      <button class="chip" onclick="chip(100)">+100 Wh</button>
    </div>
    <label>Jumlah</label>
    <div class="flex">
      <input type="number" id="addVal" step="any" placeholder="0" oninput="preview()">
      <select id="addUnit" style="width:92px" onchange="preview()"><option value="Wh" selected>Wh</option><option value="kWh">kWh</option></select>
    </div>
    <div class="sub" id="prev" style="margin-top:8px"></div>
    <button class="btn" onclick="addLimit()">TAMBAH</button>
    <div class="msg" id="addMsg"></div>
  </div>
</details>

<details class="card">
  <summary><span class="l">WiFi Internet</span><span class="sub" id="wifiStatus" style="margin:0 10px 0 auto">...</span></summary>
  <div class="body">
    <div class="sub" id="wifiInfo">Memuat status...</div>
    <label>SSID router / hotspot</label>
    <input id="wifiSsid" type="text" maxlength="32" placeholder="Nama WiFi" autocomplete="off">
    <label>Password WiFi</label>
    <input id="wifiPass" type="password" maxlength="64" placeholder="Kosong jika WiFi terbuka" autocomplete="new-password">
    <button class="btn" onclick="wifiSave()">SIMPAN &amp; HUBUNGKAN</button>
    <div class="msg" id="wifiMsg"></div>
    <div class="sub">AP SmartMeterX6 tetap aktif di 192.168.4.1.</div>
  </div>
</details>

<details class="card">
  <summary><span class="l">Telegram</span><span class="sub" id="tgStatus" style="margin:0 10px 0 auto">...</span></summary>
  <div class="body">
    <label style="margin-top:0">Token bot (kosongkan jika tidak diubah)</label>
    <input type="password" id="tgBot" placeholder="123456789:AA..." autocomplete="off">
    <label>Chat ID</label>
    <div class="flex">
      <input type="text" id="tgChat" inputmode="numeric" placeholder="8012345678">
      <button class="chip" onclick="tg('/telegramdetect')">Deteksi</button>
    </div>
    <div class="flex" style="margin-top:12px">
      <button class="btn" style="margin:0" onclick="tgSave()">SIMPAN</button>
      <button class="btn alt" style="margin:0" onclick="tg('/telegramtest')">TES</button>
    </div>
    <div class="msg" id="tgMsg">Deteksi: kirim /start ke bot terlebih dahulu.</div>
  </div>
</details>

</div>

<script>
const TARIF = 1444.7, MAXP = 60, CIRC = 477.5;
const $ = id => document.getElementById(id);
const H = { power: [], current: [], voltage: [] };
const COL = { power: '#fb923c', current: '#38bdf8', voltage: '#fbbf24' };
let tab = 'power', limit = 0.5, wasTripped = false;

async function api(url, opt) {
  const r = await fetch(url, opt);
  if (r.status === 401) { location.reload(); throw new Error('auth'); }
  return r;
}
function post(url, body) {
  return api(url, { method: 'POST', headers: { 'Content-Type': 'application/x-www-form-urlencoded' }, body: body || '' });
}
const fmtE = x => x < 1 ? (x * 1000).toFixed(x < 0.1 ? 2 : 1) + ' Wh' : x.toFixed(3) + ' kWh';
const rp = n => 'Rp ' + (n < 100 ? n.toFixed(2).replace('.', ',') : Math.round(n).toLocaleString('id-ID'));
function show(el, ok, t) { el.style.color = ok ? 'var(--g)' : 'var(--r)'; el.textContent = t; }
function setPill(cls, text) { $('pill').className = 'pill ' + cls; $('pillText').textContent = text; }
function fmtTime(h) {
  if (!isFinite(h) || h <= 0) return '-';
  const s = Math.max(1, Math.round(h * 3600));
  if (s < 60) return s + ' dtk';
  if (s < 3600) return String(Math.floor(s / 60)).padStart(2, '0') + ':' + String(s % 60).padStart(2, '0');
  const hh = Math.floor(s / 3600);
  return hh >= 100 ? '>100 jam' : hh + 'j ' + Math.floor((s % 3600) / 60) + 'm';
}
function tween(el, to, dec) {
  const from = parseFloat(el.dataset.v || '0'); el.dataset.v = to;
  const t0 = performance.now(), dur = 600;
  (function f(t) {
    const k = Math.min(1, (t - t0) / dur), e = 1 - Math.pow(1 - k, 3);
    el.textContent = (from + (to - from) * e).toFixed(dec);
    if (k < 1) requestAnimationFrame(f);
  })(t0);
}

async function update() {
  try {
    const d = await (await api('/data?t=' + Date.now(), { cache: 'no-store' })).json();
    limit = Number(d.limit);
    const e = Number(d.energy), p = Number(d.power), v = Number(d.voltage), i = Number(d.current);
    const wh = limit < 1, k = wh ? 1000 : 1, dec = wh ? (limit < 0.1 ? 2 : 1) : 3, un = wh ? 'Wh' : 'kWh';

    tween($('power'), p, 0); tween($('energy'), e * k, dec); $('energyUnit').textContent = un;
    tween($('voltage'), v, 1); tween($('current'), i, 2);

    const pct = Math.min(100, Math.max(0, e / limit * 100));
    tween($('pct'), pct, 1);
    const pr = $('prog');
    pr.style.strokeDashoffset = CIRC * (1 - pct / 100);
    pr.style.color = d.tripped ? '#f43f5e' : pct >= 90 ? '#f43f5e' : pct >= 70 ? '#fbbf24' : '#34d399';
    $('used').textContent = (e * k).toFixed(dec) + ' / ' + (limit * k).toFixed(dec) + ' ' + un;
    $('remKwh').textContent = (Math.max(0, limit - e) * k).toFixed(dec) + ' ' + un;
    $('costLimit').textContent = rp(limit * TARIF);
    $('remain').textContent = d.tripped ? '-' : (p > 1 ? fmtTime((limit - e) * 1000 / p) : '-');

    H.power.push(p); H.current.push(i); H.voltage.push(v);
    for (const key in H) if (H[key].length > MAXP) H[key].shift();
    draw(); preview();

    document.body.classList.toggle('trip', d.tripped);
    if (d.tripped && !wasTripped) {
      document.body.classList.add('shake');
      setTimeout(() => document.body.classList.remove('shake'), 600);
      if (navigator.vibrate) navigator.vibrate([200, 100, 200]);
    }
    wasTripped = d.tripped;
    $('alert').classList.toggle('hidden', !d.tripped);
    $('resetBtn').disabled = !d.tripped;
    $('relay').textContent = d.tripped ? 'TERPUTUS' : 'NORMAL';
    $('relay').style.color = d.tripped ? 'var(--r)' : 'var(--g)';
    setPill(d.tripped ? 'bad' : '', d.tripped ? 'TRIP' : 'ONLINE');
  } catch (err) {
    if (err.message !== 'auth') setPill('off', 'TERPUTUS');
  }
}

function range(k, d) {
  let min = 0, max = Math.max(...d, 1) * 1.15;
  if (k === 'current') max = Math.max(...d, 0.5) * 1.2;
  if (k === 'voltage' && d.length) {
    const lo = Math.min(...d), hi = Math.max(...d);
    min = Math.max(0, lo - 10); max = Math.max(hi + 10, min + 20);
  }
  return [min, max];
}

function draw() {
  const c = $('chart'), x = c.getContext('2d'), dpr = window.devicePixelRatio || 1;
  const w = c.clientWidth, h = c.clientHeight;
  if (c.width !== Math.round(w * dpr)) { c.width = Math.round(w * dpr); c.height = Math.round(h * dpr); }
  x.setTransform(dpr, 0, 0, dpr, 0, 0);
  x.clearRect(0, 0, w, h);

  const d = H[tab], col = COL[tab], pad = 8;
  const [min, max] = range(tab, d);
  x.lineWidth = 1; x.strokeStyle = 'rgba(255,255,255,.07)'; x.fillStyle = '#7c8aa0'; x.font = '10px sans-serif';
  for (let i = 0; i <= 3; i++) {
    const y = pad + (h - 2 * pad) * i / 3;
    x.beginPath(); x.moveTo(0, y); x.lineTo(w, y); x.stroke();
    x.fillText((max - (max - min) * i / 3).toFixed(tab === 'current' ? 2 : 0), 4, i === 0 ? y + 11 : y - 3);
  }
  if (d.length < 2) return;

  const step = w / (MAXP - 1);
  const pts = d.map((v, i) => [w - (d.length - 1 - i) * step, pad + (h - 2 * pad) * (1 - (v - min) / (max - min))]);

  const g = x.createLinearGradient(0, 0, 0, h);
  g.addColorStop(0, col + '55'); g.addColorStop(1, col + '00');
  x.beginPath(); x.moveTo(pts[0][0], h);
  pts.forEach(p => x.lineTo(p[0], p[1]));
  x.lineTo(pts[pts.length - 1][0], h); x.closePath(); x.fillStyle = g; x.fill();

  x.save();
  x.shadowColor = col; x.shadowBlur = 10;
  x.beginPath(); pts.forEach((p, i) => i ? x.lineTo(p[0], p[1]) : x.moveTo(p[0], p[1]));
  x.strokeStyle = col; x.lineWidth = 2.2; x.lineJoin = 'round'; x.stroke();
  const L = pts[pts.length - 1];
  x.beginPath(); x.arc(L[0] - 3, L[1], 4, 0, 7); x.fillStyle = '#fff'; x.fill();
  x.restore();
}

$('tabs').addEventListener('click', ev => {
  const k = ev.target.dataset.k; if (!k) return;
  tab = k;
  [...$('tabs').children].forEach(b => b.classList.toggle('on', b.dataset.k === k));
  draw();
});
window.addEventListener('resize', draw);

function chip(n) {
  $('addUnit').value = 'Wh';
  $('addVal').value = (parseFloat($('addVal').value) || 0) + n;
  preview();
}
function preview() {
  const v = parseFloat($('addVal').value) || 0;
  if (v <= 0) { $('prev').textContent = ''; return; }
  const add = $('addUnit').value === 'Wh' ? v / 1000 : v, nl = limit + add;
  $('prev').textContent = 'Limit baru ' + fmtE(nl) + ' · ' + rp(nl * TARIF);
}
async function addLimit() {
  const v = parseFloat($('addVal').value), m = $('addMsg');
  if (!(v > 0)) { show(m, false, 'Masukkan nilai lebih dari 0.'); return; }
  const kwh = $('addUnit').value === 'Wh' ? v / 1000 : v;
  try {
    const r = await post('/addlimit', 'add=' + kwh);
    show(m, r.ok, await r.text());
    if (r.ok) { $('addVal').value = ''; update(); }
  } catch (e) { if (e.message !== 'auth') show(m, false, 'Koneksi gagal.'); }
}
async function doReset() {
  const m = $('relayMsg');
  try { const r = await post('/reset'); show(m, r.ok, await r.text()); update(); }
  catch (e) { if (e.message !== 'auth') show(m, false, 'Reset gagal.'); }
}
async function logout() { try { await post('/logout'); } catch (e) {} location.reload(); }

async function tgInfo() {
  try {
    const d = await (await api('/telegram', { cache: 'no-store' })).json();
    const e = $('tgStatus');
    e.style.color = d.configured ? 'var(--g)' : 'var(--a)';
    e.textContent = d.configured ? 'Aktif ' + d.tokenHint : 'Belum diatur';
  } catch (e) {}
}
async function tg(url, extra) {
  const m = $('tgMsg');
  m.style.color = 'var(--m)'; m.textContent = 'Memproses...';
  try {
    const r = await post(url, extra);
    show(m, r.ok, await r.text());
    if (r.ok && url === '/telegram') $('tgBot').value = '';
    tgInfo();
  } catch (e) { if (e.message !== 'auth') show(m, false, 'Koneksi gagal.'); }
}
function tgSave() {
  tg('/telegram', 'bot=' + encodeURIComponent($('tgBot').value) + '&chat=' + encodeURIComponent($('tgChat').value));
}

async function wifiInfo() {
  try {
    const r = await api('/wifi', { cache: 'no-store' });
    if (!r.ok) return;
    const d = await r.json();
    $('wifiStatus').textContent = d.connected ? 'Terhubung' : 'Offline';
    $('wifiStatus').style.color = d.connected ? 'var(--g)' : 'var(--a)';
    $('wifiInfo').textContent = d.connected ? d.ssid + ' · IP: ' + d.ip : 'Belum terhubung' + (d.ssid ? ' · ' + d.ssid : '');
  } catch (e) {}
}
async function wifiSave() {
  const ssid = $('wifiSsid').value, pass = $('wifiPass').value, msg = $('wifiMsg');
  if (!ssid.length) { show(msg, false, 'Isi SSID terlebih dahulu.'); return; }
  msg.textContent = 'Menyimpan...';
  try {
    const r = await post('/wifi', 'ssid=' + encodeURIComponent(ssid) + '&pass=' + encodeURIComponent(pass));
    show(msg, r.ok, await r.text());
    if (r.ok) { $('wifiPass').value = ''; setTimeout(wifiInfo, 1500); }
  } catch (e) { if (e.message !== 'auth') show(msg, false, 'Koneksi gagal.'); }
}
wifiInfo();
setInterval(wifiInfo, 10000);
$('tarif').textContent = '1 kWh = Rp ' + Math.floor(TARIF).toLocaleString('id-ID') + ',' + TARIF.toFixed(2).split('.')[1];
tgInfo();
update();
setInterval(update, 1000);
</script>
</body>
</html>

)rawliteral";
