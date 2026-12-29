// GÉNÉRÉ par tools/embed_ui.py à partir de ui/index.html et ui/en.json : ne pas modifier à la main.
#pragma once
namespace soriq::ui {
static const char* const kHtml = R"SORIQUI(<!doctype html>
<html lang="fr">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="soriq-token" content="%%SORIQ_TOKEN%%">
<title>Soriq · Vue Simple</title>
<style>
:root{--bg:#0D0A18;--surface:#171228;--surface2:#211A38;--border:#34294F;--input:#8A7CB0;--text:#F3F0FA;--muted:#B4AACB;--accent:#FF2E9A;--on-accent:#12060D;--cyan:#21E6D1;--on-cyan:#04201C;--violet:#B58CFF;--danger:#FF6B6B;--ok:#3DDC97;--warn:#FFC247;--clip:#FF4D4D}
*{box-sizing:border-box}
html,body{margin:0;background:var(--bg);color:var(--text);font:14px/20px system-ui,"Segoe UI",Roboto,sans-serif}
button,input,summary{font:inherit;color:inherit}
:focus-visible{outline:2px solid var(--cyan);outline-offset:2px}
header{display:flex;align-items:center;gap:16px;padding:12px 24px;border-bottom:1px solid var(--border);background:var(--surface);flex-wrap:wrap}
.logo{display:flex;align-items:center;gap:10px;font-size:20px;line-height:28px;font-weight:700;letter-spacing:-.01em;color:var(--text)}
.chip{padding:2px 10px;border-radius:999px;border:1px solid var(--border);font-size:12px;line-height:16px;font-weight:600;color:var(--muted)}
.chip.ok{color:var(--ok);border-color:var(--ok)}.chip.bad{color:var(--danger);border-color:var(--danger)}
.spacer{flex:1}.nomargin{margin:0}
.restart{display:flex;align-items:center;gap:8px;flex-wrap:wrap}#restart-ask[hidden],#audio-note[hidden]{display:none}#restart-ask{display:flex;align-items:center;gap:8px;flex-wrap:wrap}.btn.warn{border-color:var(--danger);color:var(--danger)}
main{display:grid;grid-template-columns:repeat(auto-fit,minmax(340px,1fr));gap:16px;padding:16px 24px 32px;max-width:1500px;margin:0 auto}
section{background:var(--surface);border:1px solid var(--border);border-radius:16px;padding:16px}
h2{font-size:16px;line-height:24px;margin:0 0 4px;font-weight:600}
.hint{color:var(--muted);font-size:12px;line-height:16px;margin:0 0 12px}
.health .hl{font-size:13px;line-height:18px;margin:0 0 4px;font-variant-numeric:tabular-nums;overflow-wrap:anywhere}.health .verdict{font-size:13px;line-height:18px;margin:6px 0 8px;font-weight:600}.health .verdict.ok{color:var(--ok)}.health .verdict.bad{color:var(--danger)}.health .verdict.wait{color:var(--muted)}.health .verdict.warn{color:var(--warn,#FFC857)}
.health table{border-collapse:collapse;font-size:12px;line-height:16px;margin:6px 0 8px;font-variant-numeric:tabular-nums}.health th,.health td{padding:2px 14px 2px 0;text-align:left;font-weight:400}.health thead th{color:var(--muted)}.health .n{text-align:right;white-space:nowrap}.health td.worst{color:var(--cyan);font-weight:600}
.health .tools{display:flex;gap:8px;flex-wrap:wrap;margin-top:8px}.health details{margin-top:6px}.health textarea[hidden]{display:none}.health textarea{width:100%;min-height:120px;margin-top:8px;background:var(--bg);border:1px solid var(--input);border-radius:6px;padding:6px;font:12px/16px ui-monospace,Consolas,monospace}
.card{background:var(--surface2);border:1px solid var(--border);border-radius:10px;padding:12px;margin-bottom:12px}
.card h3{margin:0;font-size:14px;line-height:20px;font-weight:600;overflow-wrap:anywhere}
.row{display:grid;grid-template-columns:96px minmax(0,1fr) 52px 68px;gap:8px;align-items:center;margin-top:8px}
.row label{font-size:12px;line-height:16px;color:var(--muted)}
.row .val{font:600 12px/16px ui-monospace,Consolas,monospace;text-align:right}
input[type=range]{width:100%;accent-color:var(--accent);height:24px;margin:0}
.btn{background:var(--surface);border:1px solid var(--input);border-radius:6px;padding:4px 10px;cursor:pointer;min-height:32px}
.btn:hover{border-color:var(--cyan)}
.btn[aria-pressed=true]{background:var(--accent);border-color:var(--accent);color:var(--on-accent);font-weight:600}
.btn.on{background:var(--cyan);border-color:var(--cyan);color:var(--on-cyan);font-weight:600}
.btn.danger[aria-pressed=true]{background:var(--danger);border-color:var(--danger)}
.btn:disabled{opacity:.5;cursor:default}
.meter{height:8px;border-radius:4px;background:var(--bg);border:1px solid var(--border);overflow:hidden;margin-top:8px}
.meter i{display:block;height:100%;width:0;background:var(--ok);transition:width 60ms linear}
.meter i.warn{background:var(--warn)}.meter i.clip{background:var(--clip)}
.meterline{display:flex;justify-content:space-between;font:600 12px/16px ui-monospace,Consolas,monospace;color:var(--muted);margin-top:4px}
.fx{display:flex;gap:8px;flex-wrap:wrap;margin-top:12px}
.fx .btn{flex:1 1 140px;text-align:left}
.fxh{margin:14px 0 0;font-size:13px;line-height:18px;font-weight:600;opacity:.85}
.fx small{display:block;font-weight:400;font-size:12px;line-height:16px;opacity:.85}
details{margin-top:12px}summary{cursor:pointer;color:var(--violet);font-weight:600}
.calib{margin-top:12px;padding:12px;border:1px dashed var(--violet);border-radius:10px}
.calib p{margin:0 0 8px}.calib .big{font-size:20px;line-height:28px;font-weight:600}
.calib .bar{height:6px;border-radius:3px;background:var(--bg);overflow:hidden}.calib .bar i{display:block;height:100%;width:0;background:var(--violet)}
.pads{display:grid;grid-template-columns:repeat(auto-fill,minmax(150px,1fr));gap:8px}
.pad{background:var(--surface2);border:1px solid var(--border);border-radius:10px;padding:8px;display:flex;flex-direction:column;gap:8px}
.pad .go{min-height:56px;border-radius:6px;border:1px solid var(--input);background:var(--surface);cursor:pointer;text-align:left;padding:8px;overflow-wrap:anywhere}
.pad .go:hover{border-color:var(--cyan)}
.pad .go b{display:block;font-weight:600}.pad .go span{color:var(--muted);font-size:12px;line-height:16px}
.pad.playing .go{background:var(--accent);border-color:var(--accent);color:var(--on-accent);box-shadow:0 0 14px rgba(255,46,154,.6)}
.pad.playing .go span{color:var(--on-accent)}
.pad .dest{display:flex;gap:4px}.pad .dest .btn{flex:1;min-height:28px;padding:2px 4px;font-size:12px}
.tools{display:flex;gap:8px;margin-bottom:12px;flex-wrap:wrap}
.empty{color:var(--muted);padding:12px;border:1px dashed var(--border);border-radius:10px}
#toast{position:fixed;left:50%;bottom:16px;transform:translateX(-50%);background:var(--surface2);border:1px solid var(--danger);color:var(--text);padding:8px 16px;border-radius:10px;display:none;z-index:5}
[hidden]{display:none!important}
#simple-pads-slot{display:contents}
.views{display:flex;gap:4px;border:1px solid var(--border);border-radius:8px;padding:2px}
.views .btn{border-color:transparent;min-height:28px}
.adv{display:flex;flex-direction:column;gap:16px;padding:16px 24px 32px;max-width:1500px;margin:0 auto}
.console{display:flex;gap:12px;overflow-x:auto;align-items:flex-start;padding-bottom:8px}
.strip{flex:0 0 auto;width:214px;background:var(--surface2);border:1px solid var(--border);border-radius:12px;padding:12px;display:flex;flex-direction:column;gap:8px}
.strip.master{width:150px;border-color:var(--violet)}
.strip h3{margin:0;font-size:14px;line-height:20px;font-weight:600;overflow-wrap:anywhere}
.faders{display:flex;gap:6px;justify-content:space-between;align-items:flex-end}
.fcol{display:flex;flex-direction:column;align-items:center;gap:4px;width:56px}
.fcol label,.fcol .lab{font-size:11px;line-height:14px;color:var(--muted);text-align:center}
.vf{position:relative;width:36px;height:180px}
.vf input{position:absolute;left:50%;top:50%;width:180px;height:36px;margin:0;transform:translate(-50%,-50%) rotate(-90deg)}
.vm{width:14px;height:180px;background:var(--bg);border:1px solid var(--border);border-radius:4px;display:flex;align-items:flex-end;overflow:hidden}
.vm i{display:block;width:100%;height:0;background:var(--ok);transition:height 60ms linear}
.vm i.warn{background:var(--warn)}.vm i.clip{background:var(--clip)}
.db{font:600 12px/16px ui-monospace,Consolas,monospace;color:var(--text)}
.mini{display:flex;flex-wrap:wrap;gap:4px}
.mini .btn{min-height:28px;padding:2px 8px;font-size:12px;flex:1 1 auto}
.mini small{display:block;font-weight:400;font-size:11px;line-height:14px;opacity:.9}
.mini .btn:has(small){text-align:left;min-height:44px}
.chain{color:var(--muted);font-size:12px;line-height:16px;margin:0 0 8px}
.rackcard{margin-bottom:16px}
.rack{display:grid;grid-template-columns:repeat(auto-fill,minmax(300px,1fr));gap:12px;margin-top:8px}
.unit{border:1px solid var(--border);border-radius:10px;padding:10px;background:var(--surface2)}
.unit .head{display:flex;justify-content:space-between;align-items:center;gap:8px}
.unit .head b{font-weight:600}.unit .head small{display:block;color:var(--muted);font-size:12px;line-height:16px}
.rrow{display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1.3fr) 96px;gap:8px;align-items:center;margin-top:6px}
.rrow label{font-size:12px;line-height:16px;color:var(--muted)}
.rrow .val{font:600 12px/16px ui-monospace,Consolas,monospace;text-align:right}
.matrix{border-collapse:collapse;width:100%;max-width:640px}
.matrix th,.matrix td{padding:6px 10px;border-bottom:1px solid var(--border);text-align:left;font-weight:400}
.matrix th{color:var(--muted);font-size:12px}
.matrix .btn{min-width:92px}
.autobox{border:1px solid var(--border);border-radius:8px;padding:10px 12px;margin:0 0 12px}
.autobox .tools{margin-bottom:6px}.autobox .hint{margin:0 0 6px}.autobox .hint:last-child{margin-bottom:0}
.autoign{display:flex;flex-wrap:wrap;gap:6px;margin:6px 0 0}.autoign .btn{min-height:32px;padding:4px 10px;font-size:12px}
.addrow{display:flex;justify-content:space-between;align-items:center;gap:12px;padding:8px 0;border-bottom:1px solid var(--border)}
.addrow b{font-weight:600;overflow-wrap:anywhere}.addrow small{display:block;color:var(--muted);font-size:12px;line-height:16px}
.modes{width:max-content;max-width:100%;margin:0 0 8px}
.kind{display:inline-block;margin-left:8px;padding:0 8px;border-radius:999px;border:1px solid var(--violet);color:var(--violet);font-size:11px;line-height:16px;font-weight:600;vertical-align:middle}
.cardhead{display:flex;justify-content:space-between;align-items:flex-start;gap:8px}
.who{display:flex;align-items:center;gap:8px;min-width:0;flex:1 1 auto}
.acts{display:flex;gap:4px;flex:0 0 auto;flex-wrap:wrap;justify-content:flex-end}
.appico{flex:0 0 auto;width:24px;height:24px;border-radius:6px;overflow:hidden;display:inline-flex;align-items:center;justify-content:center}
.appico img{width:24px;height:24px;display:block}
.appico.dev{border:1px solid var(--border);color:var(--cyan)}
.appico.ph{border:1px solid var(--violet);color:var(--violet);font-size:12px;line-height:16px;font-weight:700}
input.rn{width:100%;min-width:0;min-height:32px;padding:2px 8px;border-radius:8px;border:1px solid var(--cyan);background:var(--surface2);color:inherit;font:inherit;font-size:14px}
.btn.rm{min-height:28px;padding:2px 8px;font-size:12px;flex:0 0 auto}
.teqbox{margin-top:12px}.teq{margin-top:8px;max-width:440px}
.teqhead{display:flex;justify-content:space-between;align-items:center;gap:8px;margin-bottom:8px}
.teqcurve{width:100%;height:auto;display:block;background:var(--bg);border:1px solid var(--border);border-radius:8px}
.teqcurve .g{stroke:var(--border);stroke-width:1;fill:none}.teqcurve .z{stroke:var(--input);stroke-width:1;fill:none}
.teqcurve .c{stroke:var(--cyan);stroke-width:2;fill:none}.teqcurve.off .c{stroke:var(--muted);stroke-dasharray:4 3}
.teqcurve text{fill:var(--muted);font-size:9px}.teqcurve circle{fill:var(--accent);stroke:var(--bg);stroke-width:1}.teqcurve.off circle{fill:var(--muted)}
.teqbands{display:flex;justify-content:space-between;margin-top:8px}
.teq .vf{height:120px}.teq .vf input{width:120px}
.teq .lab{min-height:28px;display:flex;align-items:flex-end}.teq .hz{font-size:11px;line-height:14px;color:var(--muted)}
.teqpre .btn{flex:1 1 96px;text-align:center}
.vstnote{border:1px solid var(--danger);border-radius:8px;padding:8px 12px;margin:0 0 12px;display:flex;gap:8px;align-items:center;justify-content:space-between;flex-wrap:wrap}
.vstslot{background:var(--surface2);border:1px solid var(--border);border-radius:10px;padding:12px;margin-bottom:8px}
.vstslot h3{font-size:14px;line-height:20px;margin:0;font-weight:600;min-width:0;overflow-wrap:anywhere}
.vstslot .sub{color:var(--muted);font-size:12px;line-height:16px;margin:2px 0 8px;overflow-wrap:anywhere}
.vstslot .bar{display:flex;gap:6px;flex-wrap:wrap;align-items:center}
.vstslot .bar .btn{min-height:32px;font-size:12px;padding:2px 10px}
.vstslot select{min-height:32px;max-width:100%;background:var(--surface);color:inherit;border:1px solid var(--input);border-radius:6px;padding:2px 8px;font:inherit;font-size:13px}
.vstslot .err{color:var(--danger);font-size:12px;line-height:16px;margin:4px 0 8px;overflow-wrap:anywhere}
.vstslot .warn{color:var(--muted);font-size:12px;line-height:16px;margin:6px 0 0}
.vstparams{margin-top:8px;display:grid;gap:6px}
.vstparam{display:grid;grid-template-columns:minmax(80px,140px) minmax(0,1fr) minmax(48px,90px);gap:8px;align-items:center;font-size:12px}
.vstparam b{font-weight:400;overflow-wrap:anywhere}.vstparam span{color:var(--muted);text-align:right;overflow-wrap:anywhere}
.vstdirs{margin-top:8px;display:grid;gap:4px}.vstdirs .d{display:flex;gap:6px;align-items:center;justify-content:space-between;font-size:12px;color:var(--muted);overflow-wrap:anywhere}
.vstdirs input[type=text]{flex:1 1 220px;min-width:0;min-height:32px;background:var(--surface);color:inherit;border:1px solid var(--input);border-radius:6px;padding:2px 8px;font:inherit;font-size:13px}
#simple-add-slot,#adv-add-slot,#simple-vst-slot,#adv-vst-slot{display:contents}
.obs code{background:var(--bg);border:1px solid var(--border);border-radius:6px;padding:1px 6px;font:inherit;font-size:13px;overflow-wrap:anywhere}
.obs table{border-collapse:collapse;width:100%;margin:4px 0 8px}.obs th,.obs td{padding:6px 10px;border-bottom:1px solid var(--border);text-align:left;font-weight:400;font-size:13px;overflow-wrap:anywhere;vertical-align:top}.obs th{color:var(--muted);font-size:12px}
.obs td.st{white-space:nowrap}.obs td.st.off{color:var(--muted)}
#simple-obs-slot,#adv-obs-slot{display:contents}
.addact{display:flex;gap:6px;align-items:center;flex-wrap:wrap;justify-content:flex-end}
#sec-obs{grid-column:1/-1}
@media (max-width:520px){main,.adv{padding:12px}.row{grid-template-columns:70px minmax(0,1fr) 48px 62px}}
/* ---- cadre commun (design A « Studio néon propre ») ---- */
.top{position:sticky;top:0;z-index:6;padding:8px 16px;gap:12px;flex-wrap:nowrap;min-height:56px}
.engine{position:relative}
.chipbtn{display:inline-flex;align-items:center;gap:8px;min-height:40px;padding:0 14px;border:1px solid var(--border);border-radius:999px;background:var(--surface2);cursor:pointer}
.chipbtn:hover{border-color:var(--cyan)}
.chipbtn .chip{border:0;padding:0}
.chipbtn::after{content:"";width:0;height:0;border-left:5px solid transparent;border-right:5px solid transparent;border-top:6px solid var(--muted)}
.menu{position:absolute;right:0;top:calc(100% + 8px);width:min(340px,calc(100vw - 24px));background:var(--surface2);border:1px solid var(--border);border-radius:12px;padding:12px;z-index:8;box-shadow:0 14px 36px rgba(0,0,0,.55)}
.menu .restart{flex-direction:column;align-items:stretch}.menu .btn{min-height:40px;text-align:left}
.menu #restart-ask{flex-direction:column;align-items:stretch}
.top .views .btn{min-height:40px;padding:4px 14px}
.shell{display:grid;grid-template-columns:84px minmax(0,1fr) auto;align-items:start}
.rail{position:sticky;top:56px;height:calc(100vh - 56px);display:flex;flex-direction:column;gap:4px;padding:12px 8px;background:var(--surface);border-right:1px solid var(--border);overflow-y:auto}
.rb{display:flex;flex-direction:column;align-items:center;justify-content:center;gap:4px;min-height:60px;padding:6px 2px;border:1px solid transparent;border-radius:12px;background:transparent;color:var(--muted);cursor:pointer;font-size:11px;line-height:14px;font-weight:600}
.rb:hover{color:var(--text);border-color:var(--border)}
.rb[aria-current=page]{color:var(--accent);background:var(--surface2);border-color:var(--accent);box-shadow:0 0 14px rgba(255,46,154,.35)}
.rb svg{display:block}
.stage{min-width:0}
.stage main{max-width:1500px;margin:0 auto;padding:16px 20px 32px}
.stage main.adv{padding:16px 20px 32px}
.dock{position:sticky;top:56px;width:248px;height:calc(100vh - 56px);background:var(--surface);border-left:1px solid var(--border);padding:14px;overflow-y:auto}
.dock.shut{width:64px;padding:14px 8px}
.dock.shut .dockbody,.dock.shut .dockhint{display:none}
.dockhead{display:flex;align-items:center;justify-content:space-between;gap:8px;margin-bottom:8px}
.dock.shut .dockhead h2{display:none}.dock.shut .dockhead{justify-content:center}
.dockhead h2{margin:0}
.dockbtn{min-height:40px;min-width:40px;padding:2px 8px}
.dockmeters{display:flex;gap:12px;justify-content:center;margin-bottom:12px}
.dockcol{display:flex;flex-direction:column;align-items:center;gap:6px;width:84px}
.dockcol h3{margin:0;font-size:12px;line-height:16px;font-weight:600;color:var(--muted)}
.dockcol .vm{width:22px;height:200px}
.dockbody .card{margin-bottom:12px}
.dockbody .row{grid-template-columns:minmax(0,1fr) 56px}
.dockbody .row .btn{grid-column:1/-1}
.vm{position:relative}
.vm::after{content:"";position:absolute;inset:0;pointer-events:none;background:repeating-linear-gradient(to top,transparent 0 5px,var(--bg) 5px 7px)}
#sources{display:grid;grid-template-columns:repeat(auto-fill,minmax(256px,268px));gap:12px;align-items:start;justify-content:start;max-width:1388px;padding-bottom:8px}
.chan{flex:0 0 auto;width:268px;margin:0;display:flex;flex-direction:column;gap:10px;padding:12px;border-radius:14px}
.chan .cardhead{background:var(--bg);border:1px solid var(--border);border-radius:10px;padding:8px;flex-direction:column;align-items:stretch}
.chan .cardhead .acts{justify-content:flex-start}.chan .btn.rm{min-height:40px;padding:2px 12px;font-size:12px}
.chan .tools2{display:flex;gap:6px}.chan .tools2 .btn{flex:1;min-height:40px;font-size:12px}
.chbody{display:flex;gap:6px;justify-content:space-between;align-items:flex-end}
.chan .fcol{width:88px}.chan .fcol:first-child{width:36px}
.chan .fcol .lab{min-height:42px;display:flex;align-items:flex-end;justify-content:center}
.chan .vf{height:200px}.chan .vf input{width:200px}
.chan .vm{height:200px}
.mutebtn{min-height:48px;width:100%}
.gainlab{display:flex;flex-direction:column;align-items:stretch;gap:0;font-size:11px;line-height:14px;color:var(--muted);width:100%;text-align:center}.gainlab input{height:32px}
.chan .fx .btn{flex:1 1 100%;min-height:40px}
.chan .fx small{display:none}
.chan details{margin-top:4px}.chan summary{min-height:40px;display:flex;align-items:center}
.btn.on::before{content:"";display:inline-block;width:8px;height:8px;border-radius:50%;background:currentColor;margin-right:6px;vertical-align:1px}
.page-hd{margin:0 0 12px}
.page-hd h2{font-size:20px;line-height:28px}
@media (max-width:1100px){.shell{grid-template-columns:72px minmax(0,1fr)}.dock{grid-column:1/-1;position:static;width:auto;height:auto;border-left:0;border-top:1px solid var(--border)}.dock.shut{width:auto}.dockmeters{justify-content:flex-start}.dockcol .vm{height:120px}}
@media (max-width:640px){.shell{grid-template-columns:minmax(0,1fr);padding-bottom:68px}.rail{position:fixed;left:0;right:0;top:auto;bottom:0;z-index:7;height:auto;flex-direction:row;justify-content:space-between;padding:6px;border-right:0;border-top:1px solid var(--border);overflow-x:auto}.rb{flex:1 1 0;min-width:0;min-height:52px;font-size:10px;padding:6px 0}.top{flex-wrap:wrap}.stage main,.stage main.adv{padding:12px}#sources{flex-direction:column;align-items:stretch}.chan{width:auto}.chbody{justify-content:space-around}}
/* ---- fidélité aux images de référence ---- */
body{background:radial-gradient(1100px 520px at 72% -8%,rgba(123,47,247,.13),transparent 62%),var(--bg)}
header.top{background:rgba(13,10,24,.94);min-height:64px;padding:8px 20px;gap:14px}
.logo{font-size:30px;line-height:36px;font-weight:700;margin-right:6px}.logo svg{width:38px;height:42px}
.chipbtn{border-radius:12px;min-height:44px;padding:0 16px;gap:10px;background:var(--surface)}
.chip::before{content:"";display:inline-block;width:10px;height:10px;border-radius:50%;background:var(--muted);margin-right:9px;vertical-align:-1px}
.chip.ok::before{background:var(--ok);box-shadow:0 0 8px var(--ok)}.chip.bad::before{background:var(--danger);box-shadow:0 0 8px var(--danger)}
.chipbtn .chip,.chipbtn .chip.ok,.chipbtn .chip.bad{border:0;padding:0;font-size:15px;line-height:20px;font-weight:500;color:var(--text)}
.top .views{border:1px solid var(--border);border-radius:12px;padding:3px;gap:2px;background:var(--surface)}
.top .views .btn{min-height:40px;padding:4px 20px;border:0;border-radius:9px;background:none;font-size:15px;color:var(--muted)}
.top .views .btn[aria-pressed=true]{background:var(--accent);color:var(--on-accent);font-weight:600;box-shadow:0 0 16px rgba(255,46,154,.55)}
.top{min-height:64px}.rail{top:64px;height:calc(100vh - 64px)}.dock{top:64px}
.ptitle{grid-column:1/-1;margin:0 0 4px;font-size:34px;line-height:42px;font-weight:700;letter-spacing:-.01em}
.sub{font-size:20px;line-height:28px;font-weight:700;margin:0}
.stage main>section.flat{grid-column:1/-1;background:none;border:0;padding:0}
.panel{background:rgba(23,18,40,.55);border:1px solid var(--border);border-radius:18px;padding:20px}
section.panel{grid-column:1/-1}
.phead{display:flex;align-items:center;justify-content:space-between;gap:10px;margin-bottom:8px}
.stage main>section{border-radius:18px}
.hint{font-size:13px;line-height:18px}
/* curseurs : piste remplie en rose jusqu'à la poignée */
input[type=range]{-webkit-appearance:none;appearance:none;background:transparent;height:28px;--p:0%}
input[type=range]::-webkit-slider-runnable-track{height:6px;border-radius:3px;background:linear-gradient(to right,var(--accent) var(--p),#2A2142 var(--p))}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:18px;height:18px;margin-top:-6px;border-radius:50%;background:#FF4FB0;border:2px solid #FFD0EA;box-shadow:0 0 10px rgba(255,46,154,.7)}
input[type=range]::-moz-range-track{height:6px;border-radius:3px;background:#2A2142}
input[type=range]::-moz-range-progress{height:6px;border-radius:3px;background:var(--accent)}
input[type=range]::-moz-range-thumb{width:14px;height:14px;border-radius:50%;background:#FF4FB0;border:2px solid #FFD0EA}
/* niveaux : segments LED cyan > violet > rose */
.vm{background:#120D20;border-radius:5px}
.vm::after{background:repeating-linear-gradient(to top,transparent 0 5px,#120D20 5px 7px)}
.vm i,.vm i.warn,.vm i.clip{background:linear-gradient(to top,#21E6D1 0,#21E6D1 45%,#7AA2FF 62%,#B58CFF 76%,#FF2E9A 92%);background-size:100% var(--vh,176px);background-position:bottom;background-repeat:no-repeat}
.metwrap{position:relative;display:flex;gap:4px;height:200px}
.scale{position:relative;width:34px;flex:0 0 34px}
.scale span{position:absolute;left:0;right:0;transform:translateY(-50%);font:12px/14px ui-monospace,Consolas,monospace;color:var(--muted);padding-left:4px;white-space:nowrap}
/* tranches du mixeur */
.chan{width:296px;padding:16px;border-radius:18px;background:linear-gradient(180deg,rgba(33,26,56,.6),rgba(23,18,40,.6));gap:12px}
.chan .cardhead{background:none;border:0;padding:0;gap:4px}
.chan .who{gap:12px}
.chan .who h3{flex:1;min-width:0;background:var(--bg);border:1px solid var(--border);border-radius:12px;padding:9px 12px;font-size:15px;line-height:22px}
.chan .kind{display:none}
.chan .acts{justify-content:flex-end;gap:2px}
.chan .btn.rm{border:0;background:none;color:var(--muted);text-decoration:underline;text-underline-offset:3px;font-size:12px}
.chan .btn.rm:hover{color:var(--text)}
.appico{width:44px;height:44px;border-radius:50%;font-size:20px}
.appico img{width:30px;height:30px;border-radius:6px}
.appico.dev{border:2px solid var(--cyan);color:var(--cyan)}.appico.dev svg{width:22px;height:22px}
.appico.dev[data-glyph=mic]{border-color:var(--accent);color:var(--accent);box-shadow:0 0 12px rgba(255,46,154,.35)}
.appico.ph{border:0;color:#fff;font-weight:700}
.appico.pc0{background:#12B886;color:#04201C}.appico.pc1{background:#4B4DEB}.appico.pc2{background:#9B5CF6}.appico.pc3{background:#14B8D4;color:#04201C}.appico.pc4{background:#F0328F}
.chan .chbody{gap:4px}
.chan .fcol{width:92px}.chan .fcol.metcol{width:58px}
.chan .metwrap .vm{width:16px;flex:0 0 16px;height:178px;margin:11px 0;--vh:176px}
.chan .vf{width:48px;height:200px}.chan .vf input{width:200px;height:48px}
.chan .vf input::-webkit-slider-runnable-track{height:8px;border-radius:4px;background:linear-gradient(to right,var(--accent) var(--p),#241C3A var(--p))}
.chan .vf input::-webkit-slider-thumb{width:22px;height:40px;margin-top:-16px;border:0;border-radius:7px;background:linear-gradient(90deg,transparent 9px,rgba(18,6,13,.55) 9px,rgba(18,6,13,.55) 12px,transparent 12px) center/100% 16px no-repeat,linear-gradient(90deg,#FF6BC0,#FF2E9A);box-shadow:0 0 12px rgba(255,46,154,.7)}
.chan .vf input::-moz-range-thumb{width:22px;height:40px;border:0;border-radius:7px;background:#FF4FB0}
.chan .fcol .db{background:var(--bg);border:1px solid var(--border);border-radius:999px;padding:1px 10px;font-size:13px}
.chan .metcol .db{border:0;background:none;color:var(--muted);padding:0}
.chan .gainlab input{height:24px}
.mutes{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.mutebtn{display:flex;align-items:center;justify-content:center;gap:8px;min-height:44px;padding:0 8px;border:1.5px solid var(--input);background:transparent;color:var(--text);border-radius:12px;font-weight:600}
.mutebtn.cutall{border:2px solid var(--accent);color:var(--accent);box-shadow:0 0 12px rgba(255,46,154,.22)}
.btn.danger.mutebtn[aria-pressed=true]{background:var(--danger);border-color:var(--danger);color:var(--on-accent);box-shadow:0 0 14px rgba(255,107,107,.5)}
.chan .fxh{margin:2px 0 0;font-size:12px;color:var(--muted);font-weight:600}
.chan .fx{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:6px}
.chan .fx .btn{flex:none;min-height:44px;text-align:center;border-radius:12px;background:transparent;border:1px solid var(--input);color:var(--text);font-weight:400}
.chan .fx .btn.on{background:rgba(33,230,209,.12);color:var(--cyan);border:1.5px solid var(--cyan);box-shadow:0 0 10px rgba(33,230,209,.3);font-weight:600}
.chan .fx .btn.on::before{display:none}
.chan summary{color:var(--violet)}
/* bloc Sorties */
.dock{width:276px;margin:16px 16px 16px 0;height:calc(100vh - 96px);top:80px;padding:0;background:rgba(23,18,40,.6);border:1px solid var(--border);border-radius:18px;display:flex;flex-direction:column;overflow-y:auto}
.dockhead{padding:16px 18px;margin:0;border-bottom:1px solid var(--border)}
.dockhead h2{font-size:17px;letter-spacing:.06em;text-transform:uppercase;font-weight:600}
.dockbody{order:2;padding:14px}
.dockhint{order:3;padding:0 18px 14px;margin:0;font-size:11px;line-height:15px}
.dockmeters{gap:0;margin-bottom:14px}
.dockcol{width:50%;gap:10px;border-left:1px solid var(--border)}.dockcol:first-child{border-left:0}
.dockcol h3{display:flex;flex-direction:column;align-items:center;gap:4px;font-size:16px;line-height:22px;font-weight:600;color:var(--text)}
.dockmw{height:200px;justify-content:center;gap:6px}
.dockmw .vm{width:20px;height:200px;flex:0 0 20px;margin:0;--vh:198px}
.dockmw .scale{width:30px;flex:0 0 30px}
.db.pill{background:var(--bg);border:1px solid var(--border);border-radius:999px;padding:2px 10px;font-size:12px;white-space:nowrap}
.dockbody .card{background:none;border:0;padding:0;margin:0}
.dockbody .volcard{border-top:1px solid var(--border);padding-top:12px;margin-top:12px}
.dockbody .row{grid-template-columns:minmax(0,1fr) 52px;margin-top:4px}
.btn.limbtn,.btn.limbtn[aria-pressed=true],.btn.limbtn.on{border:0;background:none;color:var(--text);font-weight:500;font-size:15px;display:flex;justify-content:center;align-items:center;gap:8px;margin-bottom:2px}
.btn.limbtn::before,.btn.limbtn.on::before{content:"";display:inline-block;width:10px;height:10px;margin:0;border-radius:50%;background:var(--muted)}
.btn.limbtn[aria-pressed=true]::before{background:var(--ok);box-shadow:0 0 8px var(--ok)}
/* soundboard */
.padtools{justify-content:flex-end;margin-bottom:14px}
.btn.stopall{display:inline-flex;align-items:center;gap:10px;min-height:48px;padding:0 22px;border:2px solid var(--accent);background:transparent;color:var(--accent);border-radius:12px;font-weight:600;font-size:15px;box-shadow:0 0 12px rgba(255,46,154,.22)}
.stopall .sq{width:16px;height:16px;border-radius:3px;background:var(--accent)}
.pads{grid-template-columns:repeat(auto-fill,minmax(250px,1fr));gap:14px}
.pad{--pc:var(--accent);padding:14px;gap:12px;border-radius:16px;border:1.5px solid var(--border);background:rgba(23,18,40,.6)}
.pad.c1{--pc:var(--cyan)}.pad.c2{--pc:#8B7BFF}
.pad.routed{border-color:var(--pc);box-shadow:0 0 12px color-mix(in srgb,var(--pc) 35%,transparent)}
.pad.playing{background:color-mix(in srgb,var(--pc) 16%,var(--surface));box-shadow:0 0 24px color-mix(in srgb,var(--pc) 65%,transparent)}
.pad .go,.pad.playing .go{display:flex;align-items:center;gap:14px;min-height:60px;padding:0;border:0;border-radius:10px;background:none;box-shadow:none;color:var(--text);text-align:left}
.pad .go:hover{border:0}
.pad .go .ini{flex:0 0 52px;width:52px;height:52px;border-radius:50%;display:flex;align-items:center;justify-content:center;font-size:22px;font-weight:700;background:var(--pc);color:#12060D}
.pad.c2 .go .ini{color:#fff;background:#6B5CF0}
.pad .go .nm{min-width:0}.pad .go b{font-size:17px;line-height:24px}
.pad .go .dur,.pad.playing .go span.dur{display:block;font-size:15px;line-height:22px;color:var(--muted)}
.pad.playing .go span.dur{color:var(--text)}
.pad .dest{gap:10px}
.btn.sw,.btn.sw[aria-pressed=true],.btn.sw.on{flex:1;min-height:76px;display:grid;grid-template-columns:auto 1fr;grid-template-rows:auto auto;align-items:center;gap:8px 8px;padding:10px 12px;text-align:left;border:1px solid var(--border);border-radius:12px;background:rgba(13,10,24,.55);color:var(--muted);font-size:14px;font-weight:400}
.btn.sw svg{color:var(--violet)}
.btn.sw[aria-pressed=true]{color:var(--text)}
.btn.sw::before,.btn.sw.on::before{content:none;display:none}
.btn.sw::after{content:"";grid-column:1/-1;width:44px;height:22px;border-radius:11px;background:radial-gradient(circle at 11px 50%,#C8C2DC 0 8px,transparent 9px),#3A3158}
.btn.sw[aria-pressed=true]::after{background:radial-gradient(circle at 33px 50%,#fff 0 8px,transparent 9px),var(--pc);box-shadow:0 0 10px color-mix(in srgb,var(--pc) 60%,transparent)}
/* page Sources */
.autobox{border:0;padding:0;margin:0 0 14px;background:none}
#auto-toggle,#auto-toggle[aria-pressed=true],#auto-toggle.on{display:flex;align-items:center;gap:16px;min-height:48px;padding:0;border:0;background:none;color:var(--text);font-size:18px;font-weight:500}
#auto-toggle::before,#auto-toggle.on::before{content:"";display:block;flex:0 0 56px;width:56px;height:30px;margin:0;border-radius:15px;background:radial-gradient(circle at 15px 50%,#C8C2DC 0 11px,transparent 12px),#3A3158}
#auto-toggle[aria-pressed=true]::before{background:radial-gradient(circle at 41px 50%,#fff 0 11px,transparent 12px),linear-gradient(90deg,#FF2E9A,#FF5CB8);box-shadow:0 0 14px rgba(255,46,154,.6)}
.modes{width:100%;max-width:none;margin:0 0 16px;gap:28px;padding:0;border:0;border-bottom:1px solid var(--border);border-radius:0;background:none}
.modes .btn,.modes .btn[aria-pressed=true]{min-height:50px;padding:0 24px;border:0;border-bottom:3px solid transparent;border-radius:0;background:none;color:var(--muted);font-size:18px;margin-bottom:-1px}
.modes .btn[aria-pressed=true]{color:var(--accent);border-bottom-color:var(--accent);font-weight:600}
.twocol{display:grid;grid-template-columns:repeat(auto-fit,minmax(400px,1fr));gap:20px;align-items:start}
.addrow{background:rgba(13,10,24,.55);border:1px solid var(--border);border-radius:14px;padding:12px 16px;margin-bottom:12px}
.addrow .who{gap:16px}.addrow b{font-size:17px;line-height:24px}
.addrow small{font-size:15px;line-height:22px;margin-top:2px}
.addrow small::before{content:"";display:inline-block;width:10px;height:10px;border-radius:50%;background:#6E6490;margin-right:9px}
.addrow small.live{color:var(--ok)}.addrow small.live::before{background:var(--ok);box-shadow:0 0 8px var(--ok)}
.addrow .btn{min-height:44px;padding:0 22px;border:2px solid var(--accent);background:none;color:var(--accent);border-radius:10px;font-size:15px}
.addrow .btn:disabled{border-color:var(--border);color:var(--muted);opacity:1}
.addrow .btn:hover{border-color:var(--accent);box-shadow:0 0 10px rgba(255,46,154,.4)}
.arow .addact .btn{min-height:44px}
.arow-main{flex:1;min-width:0}.arow-meter{display:flex;align-items:center;gap:14px;margin-top:6px}
.arow-meter .db{min-width:56px;text-align:right;font-size:14px;font-weight:500;color:var(--text)}
.hm{position:relative;flex:1;height:12px;border-radius:6px;overflow:hidden;background:linear-gradient(to right,#21E6D1,#7AA2FF 45%,#B58CFF 65%,#FF2E9A)}
.hm i{position:absolute;right:0;top:0;bottom:0;width:100%;background:#120D20;transition:width 60ms linear}
.hm::after{content:"";position:absolute;inset:0;pointer-events:none;background:repeating-linear-gradient(to right,transparent 0 9px,#120D20 9px 12px)}
#sec-obs,#sec-vst{margin-top:8px}
@media (max-width:1100px){.dock{margin:0 0 0 0;border-radius:0;border:0;border-top:1px solid var(--border);width:auto;height:auto;position:static}.dockcol{width:auto;flex:1}}
@media (max-width:640px){.ptitle{font-size:28px;line-height:34px}.chan{width:auto}.twocol{grid-template-columns:minmax(0,1fr)}.addrow{flex-wrap:wrap}}
/* rail large : icône + texte à côté */
@media (min-width:1200px){
.shell{grid-template-columns:232px minmax(0,1fr) auto}
.rail{padding:16px 12px;gap:6px}
.rb{position:relative;flex-direction:row;justify-content:flex-start;gap:18px;min-height:56px;padding:0 18px;font-size:17px;line-height:24px;font-weight:500;border-radius:14px;border-color:transparent}
.rb svg{width:28px;height:28px}
.rb[aria-current=page]{color:var(--accent);background:linear-gradient(90deg,rgba(255,46,154,.28),rgba(255,46,154,.07));border-color:transparent;box-shadow:none}
.rb[aria-current=page]::before{content:"";position:absolute;left:-12px;top:6px;bottom:6px;width:5px;border-radius:0 4px 4px 0;background:var(--accent);box-shadow:0 0 12px var(--accent)}
}

/* retouches après les premières captures */
.menu{left:0;right:auto}
.rm svg{display:none}
.chan .cardhead{flex-direction:row;align-items:center;gap:6px}
.chan .acts{flex-direction:column;gap:0;justify-content:center}
.chan .btn.rm{position:relative;display:flex;align-items:center;justify-content:center;width:28px;min-height:24px;height:24px;padding:0;text-decoration:none;border-radius:6px}
.chan .rm svg{display:block}
.chan .rm .t{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0);white-space:nowrap}
.chan .btn.rm:hover{background:var(--surface);color:var(--text)}
.chan{width:264px;padding:14px}
.chan .fcol{width:82px}.chan .fcol.metcol{width:56px}
.chan .vf{width:44px}
.dock{width:252px}
@media (min-width:1200px){.shell{grid-template-columns:216px minmax(0,1fr) auto}}
.appico.ph{font-size:20px;line-height:28px}
.appico:not(.ph):not(.dev){background:var(--bg);border:1px solid var(--border)}
.phead{flex-wrap:wrap}
.phead .btn{white-space:nowrap}
input[type=range]::-webkit-slider-runnable-track{background:linear-gradient(to right,var(--accent) var(--p),#3A3158 var(--p))}

.chan .chbody{align-items:flex-start}
.strip .appico{width:32px;height:32px;font-size:15px;line-height:20px}.strip .appico img{width:22px;height:22px}.strip .appico.dev svg{width:16px;height:16px}
@media (max-width:640px){.rail{top:auto;height:auto}.top{padding:8px 12px}}
@media (max-width:640px){.chan{width:auto}.chan .fcol{width:auto;flex:1 1 0}.chan .fcol.metcol{flex:0 0 56px}.chan .vf{width:100%}.chan .metwrap .scale{width:34px}}
.pad .go .ini{font-style:normal}
.chan .row{grid-template-columns:86px minmax(0,1fr) 52px;gap:6px}.chan .row>span:last-child:empty{display:none}

/* ===== fidélité 2 : Stream, Santé, Réglages ===== */
.av{flex:0 0 auto;width:34px;height:34px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;font-style:normal;font-weight:700;font-size:16px;color:#fff;background:#4B4DEB}
.av::before{content:attr(data-l)}.av.big{width:44px;height:44px;font-size:20px}
.av.pc0{background:#12B886;color:#04201C}.av.pc1{background:#4B4DEB}.av.pc2{background:#9B5CF6}.av.pc3{background:#14B8D4;color:#04201C}.av.pc4{background:#F0328F}
.btn.pinkout{background:transparent;border:1.5px solid var(--accent);color:var(--accent);border-radius:12px;min-height:44px;padding:0 18px;font-weight:500;display:inline-flex;align-items:center;justify-content:center;gap:10px}
.btn.pinkout:hover{background:rgba(255,46,154,.12);box-shadow:0 0 14px rgba(255,46,154,.35)}.btn.pinkout.wide{width:100%}
.btn.pinkout.on::before{display:none}
/* Stream */
.stage main>section.obs{background:none;border:0;padding:0}.obs .panel{padding:20px 24px}
.obs table.obstab{width:100%;border-collapse:separate;border-spacing:0;margin:0 0 8px}
.obs table.obstab thead th{color:var(--muted);font-size:13px;padding:6px 10px 10px;border-bottom:1px solid var(--border)}
.obs table.obstab td{padding:10px;border-bottom:1px solid var(--border);vertical-align:middle;font-size:14px}.obs table.obstab tr:last-child td{border-bottom:0}
.obs table.obstab td:first-child{min-width:150px}.obs table.obstab .otn{display:flex;align-items:center;gap:10px}.obs table.obstab .otn .av{width:30px;height:30px;font-size:14px}
.obs table.obstab td.st::before{content:"";display:inline-block;width:9px;height:9px;border-radius:50%;background:var(--ok);box-shadow:0 0 8px var(--ok);margin-right:8px}.obs table.obstab td.st.off::before{background:var(--muted);box-shadow:none}
@media (max-width:640px){.obs table.obstab,.obs table.obstab tbody,.obs table.obstab tr,.obs table.obstab td{display:block;width:100%}.obs table.obstab thead{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}.obs table.obstab tr{padding:8px 0;border-bottom:1px solid var(--border)}.obs table.obstab tr:last-child{border-bottom:0}.obs table.obstab td{border:0;padding:3px 4px}.obs table.obstab td:first-child{min-width:0}.obs .panel{padding:16px}}
/* Santé */
.stage .health{display:grid;grid-template-columns:minmax(0,1fr) 340px;gap:20px;align-items:start;background:none;border:0;padding:0}
.stage .health .verdict{display:flex;align-items:center;gap:16px;margin:0 0 18px;padding:18px 22px;border-radius:18px;border:1.5px solid var(--border);background:rgba(23,18,40,.55);font-size:22px;line-height:30px;font-weight:700}
.stage .health .verdict::before{content:"…";flex:0 0 auto;width:44px;height:44px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;border:2px solid currentColor;font-size:24px;line-height:1}
.stage .health .verdict.ok{border-color:var(--ok);background:rgba(61,220,151,.1);box-shadow:0 0 22px rgba(61,220,151,.18)}.stage .health .verdict.ok::before{content:"✓"}
.stage .health .verdict.warn{border-color:var(--warn);background:rgba(255,194,71,.08);color:var(--warn)}.stage .health .verdict.warn::before{content:"!"}
.stage .health .verdict.bad{border-color:var(--danger);background:rgba(255,107,107,.08)}.stage .health .verdict.bad::before{content:"×"}
.stage .health .sub2,.stage .gauge .sub2{font-size:20px;line-height:28px;font-weight:700;margin:0 0 8px}
.health .hl{font-size:13px;color:var(--muted)}
.health details:first-of-type>summary{font-size:20px;line-height:28px;font-weight:700;color:var(--text)}.health details{margin-top:10px;border:1px solid var(--border);border-radius:14px;padding:6px 14px 10px;background:rgba(23,18,40,.45)}.health summary{cursor:pointer;min-height:36px;display:flex;align-items:center;font-size:14px}
.health table{width:100%;font-size:14px;line-height:20px;border-collapse:separate;border-spacing:0}
.health thead th{color:var(--muted);font-size:13px;padding:6px 10px;border-bottom:1px solid var(--border)}
.health td,.health th{padding:8px 10px}.health tbody tr:not(:last-child)>*{border-bottom:1px solid var(--border)}
.health table.stages tbody{counter-reset:st}.health table.stages tbody th{display:flex;align-items:center;gap:12px}
.health table.stages tbody th::before{counter-increment:st;content:counter(st);flex:0 0 auto;width:26px;height:26px;border-radius:50%;background:rgba(123,47,247,.35);border:1px solid var(--violet);color:var(--text);display:inline-flex;align-items:center;justify-content:center;font-size:13px;font-weight:700}
.health td.n.worst{color:var(--warn);font-weight:700}
.health .tools{margin-top:16px;gap:12px}.health .tools .btn{border-radius:12px;min-height:44px;padding:0 18px}
.health .tools .btn:not(.pinkout){background:transparent;border:1.5px solid var(--input)}
.hright{position:sticky;top:84px}
.gauge .garc{position:relative;margin:6px auto 0;max-width:260px}.gauge svg{display:block;overflow:visible}
.gauge .gtrack,.gauge .gfill{fill:none;stroke-width:14;stroke-linecap:round}.gauge .gtrack{stroke:var(--border)}
.gauge .gfill{stroke:var(--ok);filter:drop-shadow(0 0 6px currentColor);color:var(--ok);transition:stroke-dasharray .3s}.gauge .gfill.warn{stroke:var(--warn);color:var(--warn)}.gauge .gfill.bad{stroke:var(--danger);color:var(--danger)}.gauge .gfill.wait{stroke:var(--muted);color:var(--muted)}
.gauge .gtxt{position:absolute;left:0;right:0;bottom:6px;display:flex;flex-direction:column;align-items:center}.gauge .gval{font-size:30px;line-height:36px;font-weight:700}.gauge .gcap{color:var(--muted);font-size:13px}
.gauge .gpillrow{display:flex;justify-content:center;margin:10px 0}.gauge .gpill{padding:4px 16px;border-radius:999px;border:1.5px solid var(--ok);color:var(--ok);font-size:14px;font-weight:600;background:rgba(61,220,151,.1)}
.gauge .gpill.warn{border-color:var(--warn);color:var(--warn);background:rgba(255,194,71,.1)}.gauge .gpill.bad{border-color:var(--danger);color:var(--danger);background:rgba(255,107,107,.1)}.gauge .gpill.wait{border-color:var(--input);color:var(--muted);background:none}
.gauge .gsub{text-align:center}
@media (max-width:1100px){.stage .health{grid-template-columns:minmax(0,1fr)}.hright{position:static}}
/* Réglages */
#set-body{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:20px;align-items:start}
.setp.wide{grid-column:1/-1}
.sethead{display:flex;align-items:center;gap:16px;margin-bottom:16px}.sethead h3{margin:0;font-size:26px;line-height:32px;font-weight:700}
.sico{width:60px;height:60px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;border:1.5px solid var(--accent);color:var(--accent);box-shadow:0 0 14px rgba(255,46,154,.3)}
.sico.violet{border-color:var(--violet);color:var(--violet);box-shadow:0 0 14px rgba(181,140,255,.3)}.sico.cyan{border-color:var(--cyan);color:var(--cyan);box-shadow:0 0 14px rgba(33,230,209,.3)}
.sico svg{width:30px;height:30px}
.flds{margin:0 0 12px;display:grid;gap:14px}.fld dt{color:var(--muted);font-size:14px;margin:0 0 6px}
.fld dd{margin:0;min-height:48px;display:flex;align-items:center;padding:0 16px;border-radius:12px;border:1px solid var(--border);background:rgba(13,10,24,.7);font-size:15px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.decks{display:grid;gap:12px}.deckrow{display:flex;align-items:center;gap:16px;padding:14px 16px;border:1px solid var(--border);border-radius:14px;background:rgba(13,10,24,.5)}
.deckrow b{display:block;font-size:17px;font-weight:600}.deckrow small{display:flex;align-items:center;gap:8px;color:var(--muted);font-size:14px;line-height:20px;margin-top:2px}
.deckrow small::before{content:"";width:9px;height:9px;border-radius:50%;background:var(--muted);flex:0 0 auto}.deckrow small.ok{color:var(--ok)}.deckrow small.ok::before{background:var(--ok);box-shadow:0 0 8px var(--ok)}
@media (max-width:900px){#set-body{grid-template-columns:minmax(0,1fr)}}

/* ===== page Voix : chaîne de modules ===== */
#page-voix>*{grid-column:1/-1}
.vtabs{display:flex;gap:6px;border-bottom:1px solid var(--border);margin:0 0 22px;flex-wrap:wrap}
.vtab{background:none;border:0;border-bottom:3px solid transparent;color:var(--text);font:inherit;font-size:17px;padding:12px 20px;min-height:48px;cursor:pointer;margin-bottom:-1px}
.vtab:hover{color:var(--accent)}.vtab[aria-selected="true"]{color:var(--accent);border-bottom-color:var(--accent);text-shadow:0 0 14px rgba(255,46,154,.5)}
.vchain{display:flex;flex-direction:column;gap:30px;max-width:980px}
.vmod,.vmodsec{position:relative;border:1px solid var(--border);border-radius:16px;background:rgba(23,18,40,.72)}
.vmod{display:grid;grid-template-columns:minmax(180px,200px) minmax(0,1fr) auto;align-items:center;gap:8px 20px;padding:14px 22px}
.vmod:not(:last-child)::after,.vmodsec:not(:last-child)::after{content:"";position:absolute;left:50%;bottom:-23px;width:2px;height:12px;background:var(--accent);transform:translateX(-50%);box-shadow:0 0 6px rgba(255,46,154,.6)}
.vmod:not(:last-child)::before,.vmodsec:not(:last-child)::before{content:"";position:absolute;left:50%;bottom:-23px;width:8px;height:8px;border-right:2px solid var(--accent);border-bottom:2px solid var(--accent);transform:translate(-50%,2px) rotate(45deg) translateY(-1px);margin-top:0;top:auto}
.vmod:not(:last-child)::before,.vmodsec:not(:last-child)::before{bottom:-22px}
.vchain:not([data-tab="chain"]) .vmod::before,.vchain:not([data-tab="chain"]) .vmod::after,.vchain:not([data-tab="chain"]) .vmodsec::before,.vchain:not([data-tab="chain"]) .vmodsec::after{display:none}
.vchain:not([data-tab="chain"]){gap:16px}
.vchain[data-tab="chain"] .vmod:not([data-in~="chain"]),.vchain[data-tab="voice"] .vmod:not([data-in~="voice"]),.vchain[data-tab="amb"] .vmod:not([data-in~="amb"]),.vchain[data-tab="vst"] .vmod{display:none}
.vchain[data-tab="voice"] .vmodsec,.vchain[data-tab="amb"] .vmodsec{display:none}
.vhead{display:flex;align-items:center;gap:12px;min-width:0}
.vico{flex:0 0 auto;width:54px;height:54px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;border:2px solid var(--accent);color:var(--accent);box-shadow:0 0 14px rgba(255,46,154,.3)}
.t-cyan .vico{border-color:var(--cyan);color:var(--cyan);box-shadow:0 0 14px rgba(33,230,209,.3)}.t-violet .vico{border-color:var(--violet);color:var(--violet);box-shadow:0 0 14px rgba(181,140,255,.3)}.t-blue .vico{border-color:#5AA9FF;color:#5AA9FF;box-shadow:0 0 14px rgba(90,169,255,.3)}
.vtitle{min-width:0}.vtitle h3{margin:0;font-size:18px;line-height:24px;font-weight:600}.vtitle small{display:block;color:var(--muted);font-size:13px;line-height:18px}
.vknobs{display:flex;align-items:center;justify-content:space-around;gap:10px 14px;flex-wrap:wrap;min-width:0}
.btn.marche{display:inline-flex;align-items:center;gap:8px;min-height:44px;padding:0 16px;border-radius:12px;background:transparent;border:1.5px solid var(--input);color:var(--muted)}
.btn.marche.on{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1);box-shadow:0 0 14px rgba(33,230,209,.35)}.btn.marche::before{display:none}
.knob{position:relative;display:flex;flex-direction:column;align-items:center;gap:2px;width:78px;touch-action:none;cursor:ns-resize;user-select:none;-webkit-user-select:none}
.kdial{position:relative;width:64px;height:64px}.kdial svg{width:64px;height:64px;display:block;overflow:visible}
.kdial input{position:absolute;inset:0;width:100%;height:100%;margin:0;opacity:0;pointer-events:none}
.ktrack,.kfill{fill:none;stroke-width:5;stroke-linecap:round}.ktrack{stroke:var(--border)}.kfill{stroke:var(--accent);filter:drop-shadow(0 0 4px currentColor);color:var(--accent)}
.knob.cyan .kfill{stroke:var(--cyan);color:var(--cyan)}.knob.violet .kfill{stroke:var(--violet);color:var(--violet)}
.kface{fill:var(--surface2);stroke:var(--border)}.ktick{stroke:var(--text);stroke-width:3;stroke-linecap:round}
.knob:focus-within .kface{stroke:var(--accent);stroke-width:2.5}.knob:focus-within{outline:2px solid var(--accent);outline-offset:3px;border-radius:12px}
.kl{font-size:13px;line-height:16px;color:var(--muted);text-align:center}.kv{font-size:14px;line-height:18px;font-weight:600;text-align:center}
.eqwrap{width:150px;max-width:100%}.eqc{display:block;width:100%;border:1px solid var(--border);border-radius:8px;background:rgba(13,10,24,.7)}.eqgrid{stroke:var(--border);stroke-width:1;fill:none}.eqline{stroke:var(--violet);stroke-width:2.5;fill:none;filter:drop-shadow(0 0 4px var(--violet))}.eqdot{fill:var(--cyan);stroke:var(--text);stroke-width:1.5}
.vpre{grid-column:1/-1;display:none;gap:8px;flex-wrap:wrap}
.vchain[data-tab="voice"] .vpre[data-pre="voice"],.vchain[data-tab="amb"] .vpre[data-pre="echo"],.vchain[data-tab="amb"] .vpre[data-pre="room"]{display:flex}
.btn.chip{border-radius:999px;min-height:40px;padding:0 16px;background:transparent;border:1.5px solid var(--input);color:var(--text)}.btn.chip.on{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1)}.btn.chip::before{display:none}
.vmodsec{padding:14px 22px}.vmodsec>h2.sub{font-size:20px;line-height:26px;margin:0 0 6px}
@media (max-width:760px){.vmod{grid-template-columns:minmax(0,1fr) auto}.vknobs{grid-column:1/-1;order:3}.knob{width:76px}.vico{width:48px;height:48px}.vico svg{width:24px;height:24px}}

/* ===== Vue Avancée : même look que le Mixeur ===== */
.strip{border-radius:16px;background:linear-gradient(180deg,rgba(33,26,56,.9),rgba(23,18,40,.9));padding:14px}
.strip .mini .btn.danger{width:100%;min-height:40px;border-radius:12px;background:transparent;border:1.5px solid var(--input);color:var(--text)}
.strip .mini .btn.danger[aria-pressed="true"]{border-color:var(--danger);color:var(--danger);background:rgba(255,107,107,.12)}
.strip .mini{display:flex;gap:6px}
.matrix{max-width:560px;border-collapse:separate;border-spacing:0}.matrix th[scope="row"]{color:var(--text);font-size:14px}
.matrix .btn{min-height:40px;border-radius:12px;background:transparent;border:1.5px solid var(--input);color:var(--muted)}
.matrix .btn.on{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1);box-shadow:0 0 12px rgba(33,230,209,.3)}
@media (prefers-reduced-motion:reduce){.meter i{transition:none}}

/* ---- v0.26 : curseur unique en dB (−60 → 0 → +60), menu ⋮, Vue Avancée visuelle ---- */
.mw2{height:260px}.mw2 .scale{width:34px;flex:0 0 34px}.scale span.boost{color:var(--violet)}
.chan .metwrap .vm.vm2,.vm.vm2{width:16px;flex:0 0 16px;height:238px;margin:11px 0;--vh:236px;position:relative}
.vm2::before{content:"";position:absolute;left:0;right:0;top:0;height:33.3%;background:rgba(181,140,255,.14);border-bottom:1px dashed rgba(181,140,255,.5);pointer-events:none}
.vm2 i{position:relative}
.vf.vf2{position:relative;width:48px;height:260px}
.vf2 .tick{position:absolute;left:1px;width:7px;height:1px;background:var(--muted);opacity:.55;transform:translateY(-.5px);pointer-events:none}
.vf2 .tick.z{width:12px;height:2px;opacity:1;background:var(--cyan);box-shadow:0 0 6px rgba(33,230,209,.7)}
.vf.vf2 input{position:absolute;left:50%;top:50%;width:260px;height:48px;margin:0;transform:translate(-50%,-50%) rotate(-90deg);background:none}
.vf2 input::-webkit-slider-runnable-track{height:8px;border-radius:4px;background:linear-gradient(to right,var(--accent) var(--p),#241C3A var(--p));box-shadow:0 0 8px rgba(255,46,154,.4)}
.vf2 input::-webkit-slider-thumb{-webkit-appearance:none;appearance:none;width:22px;height:40px;margin-top:-16px;border:0;border-radius:7px;background:linear-gradient(90deg,transparent 9px,rgba(18,6,13,.55) 9px,rgba(18,6,13,.55) 12px,transparent 12px) center/100% 16px no-repeat,linear-gradient(90deg,#FF6BC0,#FF2E9A);box-shadow:0 0 12px rgba(255,46,154,.7)}
.vf2 input::-moz-range-thumb{width:22px;height:40px;border:0;border-radius:7px;background:#FF4FB0}
.chan .fcol{width:78px}.chan .fcol.metcol{width:56px}.chan .fcol .db{white-space:nowrap}
.kebabwrap{position:relative;flex:0 0 auto}
.btn.kebab{width:40px;min-height:40px;height:40px;padding:0;border-radius:10px;background:var(--surface2);border:1px solid var(--input);color:var(--text);display:flex;align-items:center;justify-content:center}
.btn.kebab:hover,.btn.kebab[aria-expanded=true]{color:var(--text);border-color:var(--input)}
.popmenu{position:absolute;right:0;top:44px;z-index:30;min-width:170px;background:var(--surface2);border:1px solid var(--input);border-radius:12px;padding:6px;display:flex;flex-direction:column;gap:2px;box-shadow:0 8px 24px rgba(0,0,0,.5)}
.kebabwrap .popmenu .btn.rm{position:static;width:100%;height:auto;min-height:44px;padding:0 12px;justify-content:flex-start;gap:10px;text-decoration:none;color:var(--text);border:0;background:none;border-radius:8px;font-size:14px}
.kebabwrap .popmenu .btn.rm:hover{background:var(--surface)}
.kebabwrap .popmenu .rm .t{position:static;width:auto;height:auto;clip:auto;overflow:visible}
.cutall{margin-top:6px}
.chan2{width:236px;padding:14px;border-radius:18px}
.chan2 .cardhead{flex-direction:row;align-items:center;gap:6px}
.chan2 .who{flex:1;min-width:0;gap:10px}
.chan2 .who h3{flex:1;min-width:0;background:var(--bg);border:1px solid var(--border);border-radius:12px;padding:8px 10px;font-size:14px;line-height:20px}
.chan2 .kind{display:none}
.chan2 .faders{gap:4px;align-items:flex-start}
.chan2 .fcol{width:70px}.chan2 .fcol.metcol{width:52px}
.chan2 .fcol .lab{min-height:18px;display:flex;align-items:flex-end;justify-content:center}
.chan2 .fcol .db{background:var(--bg);border:1px solid var(--border);border-radius:999px;padding:1px 8px;font-size:12px;white-space:nowrap}
.chan2 .metcol .db{border:0;background:none;color:var(--muted);padding:0}
.chan2 .mutes{grid-template-columns:1fr}
.chan2 .mutebtn{min-height:40px;border-radius:12px;font-size:13px;border:1.5px solid var(--input);color:var(--text);background:transparent}
.chan2 .mutebtn[aria-pressed=true]{border-color:var(--danger);color:var(--danger);background:rgba(255,107,107,.12)}
.eqbtn{display:flex;flex-direction:column;gap:2px;width:100%;padding:6px 8px 4px;border:1px solid var(--border);border-radius:12px;background:var(--bg);color:var(--muted);cursor:pointer;text-align:left;min-height:48px}
.eqbtn:hover{border-color:var(--input)}.eqbtn .eqlab{font-size:11px;line-height:14px}
.eqmini{display:block;width:100%;height:46px}.eqmini .eqgrid{stroke:var(--border);stroke-width:1;fill:none}
.eqmini .eqline{stroke:var(--cyan);stroke-width:2;fill:none;filter:drop-shadow(0 0 3px rgba(33,230,209,.6))}.eqmini .eqdot{fill:var(--accent)}
.eqmini.off .eqline{stroke:var(--input);stroke-dasharray:4 3;filter:none}.eqmini.off .eqdot{fill:var(--input)}
.eqdrawer{margin-top:12px;padding:14px;border:1px solid var(--violet);border-radius:16px;background:rgba(23,18,40,.8)}.eqdhead{display:flex;justify-content:space-between;align-items:center;gap:8px;margin-bottom:8px}.eqdhead h3{margin:0;font-size:16px}
.fxcard h3{margin:0 0 10px}
.fxflow{list-style:none;margin:0 0 8px;padding:0;display:flex;flex-wrap:wrap;align-items:center;gap:6px 0}
.fxnode{display:flex;align-items:center}
.fxnode:not(:last-child)::after{content:"";width:22px;height:2px;margin:0 2px;background:var(--accent);box-shadow:0 0 6px rgba(255,46,154,.6);flex:0 0 auto;position:relative}
.fxnode.end span{display:flex;align-items:center;justify-content:center;min-height:44px;padding:0 14px;border:1px solid var(--border);border-radius:999px;background:var(--bg);color:var(--muted);font-weight:600;font-size:13px}
.fxcell{display:flex;flex-direction:column;align-items:center;gap:4px;width:112px}.fxsub{font-size:10px;line-height:12px;color:var(--muted);text-align:center}
.fxchip{width:112px;min-height:76px;padding:10px 6px;border-radius:14px;border:1.5px solid var(--input);background:transparent;color:var(--muted);display:flex;flex-direction:column;align-items:center;gap:4px;cursor:pointer;text-align:center;font:inherit}
.fxchip b{font-size:12px;line-height:15px;color:var(--text)}.fxchip .fxico{display:flex}
.fxchip:hover{border-color:var(--text)}
.fxchip.on{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1);box-shadow:0 0 12px rgba(33,230,209,.35)}
.fxnode.pink .fxchip.on{border-color:var(--accent);color:var(--accent);background:rgba(255,46,154,.1);box-shadow:0 0 12px rgba(255,46,154,.35)}
.fxnode.violet .fxchip.on{border-color:var(--violet);color:var(--violet);background:rgba(181,140,255,.1);box-shadow:0 0 12px rgba(181,140,255,.35)}
.fxchip:not(.on) b{color:var(--muted)}
@media (max-width:640px){.chan2{width:auto;flex:1 1 220px}.fxchip,.fxcell{width:96px}.fxnode:not(:last-child)::after{width:10px}}

.settabs{display:flex;gap:6px;flex-wrap:wrap;margin:0 0 16px;border-bottom:1px solid var(--border);padding-bottom:10px}
.btn.settab{min-height:44px;padding:0 18px;border-radius:12px;background:transparent;border:1px solid transparent;color:var(--muted);font-size:15px}
.btn.settab[aria-selected=true]{color:var(--accent);border-color:var(--accent);background:rgba(255,46,154,.1);box-shadow:0 0 12px rgba(255,46,154,.3)}
.setsel,.setnum{min-height:48px;width:100%;background:rgba(13,10,24,.7);color:var(--text);border:1px solid var(--input);border-radius:12px;padding:0 14px;font:inherit;font-size:15px}.setnum{width:110px}
.fldl{display:block;color:var(--muted);font-size:14px;margin:0 0 6px}
.btnrow{display:flex;gap:10px;flex-wrap:wrap;align-items:center}
.swrow{display:flex;justify-content:space-between;align-items:center;gap:16px;padding:14px 0;border-top:1px solid var(--border)}.swrow b{display:block;font-size:16px}.swrow small{display:block;color:var(--muted);font-size:13px;line-height:18px;margin-top:2px}
.btn.tgl{position:relative;flex:0 0 auto;width:56px;min-height:32px;height:32px;padding:0;border-radius:16px;border:1.5px solid var(--input);background:transparent}
.btn.tgl .knob{position:absolute;top:3px;left:3px;width:22px;height:22px;border-radius:50%;background:var(--muted);transition:left .12s}
.btn.tgl[aria-checked=true]{border-color:var(--cyan);background:rgba(33,230,209,.15)}.btn.tgl[aria-checked=true] .knob{left:27px;background:var(--cyan);box-shadow:0 0 8px rgba(33,230,209,.7)}
.quit{margin-top:14px;padding-top:14px;border-top:1px solid var(--border)}
.btn.quitbtn{display:inline-flex;align-items:center;gap:10px;min-height:48px;padding:0 20px;border-radius:12px;border:1.5px solid var(--danger);color:var(--danger);background:rgba(255,107,107,.08)}
.btn.quitbtn:hover{background:rgba(255,107,107,.2)}
.calm *{transition:none!important;animation:none!important}
.bye{position:fixed;inset:0;z-index:100;background:rgba(13,10,24,.96);display:flex;flex-direction:column;align-items:center;justify-content:center;gap:10px;padding:24px;text-align:center}.bye h2{margin:0;font-size:28px}.bye p{max-width:440px;color:var(--muted);margin:0}

.btn.primary{background:var(--accent);color:var(--on-accent,#12060D);border:0;min-height:48px;padding:0 22px;border-radius:12px;font-weight:700;box-shadow:0 0 14px rgba(255,46,154,.5)}.btn.primary:disabled{opacity:.4;box-shadow:none;cursor:not-allowed}
#set-body{display:block}.setpanel{max-width:760px}.setpanel .setp{margin:0}.setpanel .setp+.setp{margin-top:14px}.hkrow{display:flex;align-items:center;gap:12px;padding:12px 0;border-top:1px solid var(--border)}.hkname{flex:1;min-width:0}.hkname b{display:block;font-size:16px;overflow-wrap:anywhere}.hkname small{display:block;color:var(--muted);font-size:13px;line-height:18px;margin-top:2px}.hkname small.hkbad{color:var(--warn,#ffb454)}.btn.hkkey{min-width:220px;min-height:44px;width:auto}.btn.hkkey.set{color:var(--cyan);border-color:var(--cyan);font-weight:700}.btn.hkkey.listening{color:var(--accent);border-color:var(--accent);box-shadow:0 0 12px rgba(255,46,154,.45)}.btn.hkdel{width:44px;min-width:44px;min-height:44px;padding:0}.btn.hkdel.ghost{visibility:hidden}.hkcat>summary,.hksub>summary{display:flex;align-items:center;gap:10px;min-height:44px;cursor:pointer;list-style:none}.hkcat>summary::-webkit-details-marker,.hksub>summary::-webkit-details-marker{display:none}.hkcat>summary::before,.hksub>summary::before{content:"▸";color:var(--accent);width:14px}.hkcat[open]>summary::before,.hksub[open]>summary::before{content:"▾"}.hkcat>summary b{font-size:18px}.hksub>summary b{font-size:16px;overflow-wrap:anywhere;min-width:0}.hksub{border-top:1px solid var(--border);padding:4px 0}.hksub .hkrow,.hksub>.hint{margin-left:24px}.hkcount{margin-left:auto;min-width:26px;padding:2px 8px;border-radius:13px;border:1px solid var(--cyan);color:var(--cyan);font-size:13px;font-weight:700;text-align:center}@media(max-width:640px){.hkrow{flex-wrap:wrap}.hkname{flex-basis:100%}.btn.hkkey{flex:1;min-width:0}}.setpanel .btn.primary,.setpanel .btnrow .btn{width:auto}
.swrow .btnrow{flex-wrap:nowrap}

/* v0.27 : effets du micro rangés (onglets, tuiles, pastilles, curseurs groupés) et interrupteurs « M’entendre avec… » */
.chan .vtiles{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:6px}
.chan .vtiles .btn{display:flex;flex-direction:column;align-items:center;justify-content:center;gap:5px;min-height:64px;padding:8px 6px;border-radius:12px;background:var(--surface2);border:1px solid var(--border);color:var(--text);font-size:13px;line-height:16px;font-weight:500;text-align:center}
.chan .vtiles .btn svg{opacity:.85}
.chan .vtiles .btn:hover{border-color:var(--input)}
.chan .vtiles .btn[aria-pressed=true],.chan .vtiles .btn.on{background:rgba(33,230,209,.12);color:var(--cyan);border:1.5px solid var(--cyan);box-shadow:0 0 10px rgba(33,230,209,.3);font-weight:600}
.chan .vtiles .btn.on::before{display:none}
.fxtabs{display:flex;gap:4px;padding:3px;margin:8px 0 2px;border-radius:12px;background:var(--bg);border:1px solid var(--border)}
.fxtabs button{flex:1 1 auto;min-height:36px;padding:0 8px;border:0;border-radius:9px;background:transparent;color:var(--muted);font-size:13px;font-weight:600;cursor:pointer;white-space:nowrap}
.fxtabs button[aria-selected=true]{background:var(--surface2);color:var(--text);box-shadow:inset 0 0 0 1px var(--violet)}
.fxtabs button:focus-visible{outline:2px solid var(--cyan);outline-offset:1px}
.fxpanel{padding-top:2px}
.chan .fxpanel .fxh{margin:12px 0 0;color:var(--text);font-size:13px;opacity:1}
.chan .fxpanel .fxh small{font-weight:400;color:var(--muted);font-size:12px}
.chan .pgrid{display:grid;grid-template-columns:1fr 1fr;gap:6px;margin-top:8px}
.chan .pills{display:flex;flex-wrap:wrap;gap:6px;margin-top:8px}
.chan .pgrid .btn,.chan .pills .btn{min-height:34px;padding:0 12px;border-radius:17px;background:transparent;border:1px solid var(--input);color:var(--text);font-size:13px;font-weight:400;text-align:center}
.chan .pgrid .btn[aria-pressed=true],.chan .pgrid .btn.on,.chan .pills .btn[aria-pressed=true],.chan .pills .btn.on{background:rgba(181,140,255,.16);border:1.5px solid var(--violet);color:var(--text);font-weight:600;box-shadow:none}
.chan .pgrid .btn.on::before,.chan .pills .btn.on::before{display:none}
.mswitch{display:flex;align-items:flex-start;gap:10px;width:100%;margin-top:12px;padding:10px 12px;border-radius:12px;background:transparent;border:1px solid var(--border);color:var(--text);text-align:left;cursor:pointer}
.mswitch:focus-visible{outline:2px solid var(--cyan);outline-offset:2px}
.mswitch .mtrack{flex:none;width:36px;height:20px;margin-top:1px;border-radius:10px;background:var(--surface2);border:1px solid var(--input);position:relative}
.mswitch .mtrack i{position:absolute;top:2px;left:2px;width:14px;height:14px;border-radius:50%;background:var(--muted);transition:left .15s,background .15s}
.mswitch.on{border-color:var(--cyan);background:rgba(33,230,209,.08)}
.mswitch.on .mtrack{background:rgba(33,230,209,.25);border-color:var(--cyan)}
.mswitch.on .mtrack i{left:18px;background:var(--cyan)}
.mswitch b{display:block;font-size:13px;line-height:18px;font-weight:600}
.mswitch small{display:block;margin-top:2px;font-size:12px;line-height:16px;color:var(--muted);font-weight:400}
.calm .mswitch .mtrack i{transition:none}
.chan .calbtn{width:100%;margin-top:12px;min-height:40px;border-radius:12px;background:transparent;border:1px dashed var(--violet);color:var(--text)}
.fxgrp{padding-top:2px}
.fgroup{margin:14px 0 0;font-size:12px;line-height:16px;font-weight:700;letter-spacing:.05em;text-transform:uppercase;color:var(--violet)}
.fgroup:first-child{margin-top:8px}
.frow{margin-top:8px}
.frhead{display:flex;justify-content:space-between;align-items:baseline;gap:10px}
.frhead label{font-size:13px;line-height:18px;color:var(--text)}
.frhead .val{flex:none;font:600 12px/16px ui-monospace,Consolas,monospace;color:var(--cyan)}
.frow input[type=range]{display:block;width:100%;margin-top:2px}
.fxmon{margin:4px 0 12px}
.fxmon .mswitch{margin-top:8px}
.vmonitor{display:none;grid-column:1/-1;max-width:640px}
.vchain[data-tab="voice"] .vmonitor[data-in="voice"],.vchain[data-tab="amb"] .vmonitor[data-in="amb"]{display:block}

/* v0.29 : tuile « + » du Mixeur et sélecteur de source */
.addtile{flex:0 0 264px;width:264px;min-height:320px;align-self:stretch;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:8px;padding:16px;border-radius:18px;border:2px dashed var(--violet);background:rgba(181,140,255,.06);color:var(--text);cursor:pointer;font:inherit;text-align:center}
.addtile svg{color:var(--accent);stroke-width:2}
.offtag{display:none;flex:0 0 100%;text-align:center;margin:2px 0 0;font-size:11px;font-weight:600;padding:1px 8px;border-radius:999px;border:1px solid var(--border);color:var(--muted);white-space:nowrap;vertical-align:middle}
.off .offtag{display:block}
/* v0.59 : l'appli est muette alors qu'un autre processus du même programme joue (Discord a souvent deux processus) : on le dit et on propose de basculer */
.othernote{display:flex;align-items:center;gap:8px;flex-wrap:wrap;margin:8px 0 0;padding:8px 10px;border-radius:12px;border:1px solid var(--warn);background:rgba(255,194,71,.1);color:var(--text);font-size:13px;line-height:18px}
.othernote[hidden],.off .othernote{display:none}
.othernote .otxt{flex:1 1 160px;min-width:0;overflow-wrap:anywhere}
.othernote .btn{flex:none;min-height:36px;padding:4px 14px}
.off .who{flex-wrap:wrap}
.off .teqbox,.off .eqbtn{display:none}   /* piste dont le programme est fermé : juste la piste, comme le Soundboard ; l'égaliseur revient avec le programme */
.off .vm2,.unplug .vm2{opacity:.45}
.chan.unplug,.strip.unplug{border-color:var(--warn);border-style:dashed}
/* périphérique débranché : bandeau en haut de toutes les pages, il disparaît quand le moteur l'a repris */
.lostbar{margin:16px 24px 0;padding:10px 14px;border:1px solid var(--warn);border-radius:12px;background:rgba(255,194,71,.1);color:var(--text);font-size:14px;line-height:20px;overflow-wrap:anywhere}
.lostbar[hidden]{display:none}.lostbar p{margin:0}.lostbar p+p{margin-top:6px}.lostbar b{color:var(--warn)}
#toast.ok{border-color:var(--ok)}
.chan.off .routerow,.chan.off .teqbox,.chan.off .fxmore,.strip.off .routerow,.strip.off .eqbtn{display:none}   /* piste d'un programme fermé : juste la piste, sans tous les détails (ils reviennent avec le programme) */
.addtile b{font-size:16px}
.addtile small{font-size:13px;color:var(--muted)}
.addtile:hover{border-color:var(--accent);background:rgba(255,46,154,.08);box-shadow:0 0 18px rgba(255,46,154,.25)}
.addtile:focus-visible{outline:2px solid var(--cyan);outline-offset:3px}
.pickwrap{position:fixed;inset:0;z-index:90;display:flex;align-items:center;justify-content:center;padding:16px;background:rgba(13,10,24,.82)}
.pickpanel{width:min(560px,100%);max-height:calc(100vh - 32px);display:flex;flex-direction:column;gap:12px;padding:20px;border-radius:18px;background:var(--surface);border:1px solid var(--border);box-shadow:0 12px 40px rgba(0,0,0,.5)}
.pickpanel h2{margin:0;font-size:20px}
.pickpanel .hint{margin:0}
.pickmode{margin:0}
.pickmode .btn{min-height:40px;border-radius:20px;padding:0 16px}
.pickmode .btn[aria-pressed=true]{background:var(--surface2);color:var(--text);border:1.5px solid var(--violet);font-weight:600}
.addlist{display:grid;gap:8px;overflow-y:auto;min-height:120px;max-height:50vh}
.pickfoot{display:flex;justify-content:flex-end}
@media (max-width:640px){.addtile{flex:0 0 auto;width:auto;min-width:240px}}
#sources>.addtile,#sources>.chan{width:auto;min-width:0}
@media (max-width:640px){#sources{grid-template-columns:repeat(auto-fill,minmax(220px,1fr));max-width:none}#sources>.chan{width:auto}}

/* v0.31 : panneau VST3 aux couleurs des modules de la page Voix */
#sec-vst.vmodsec{padding:18px 22px;border-color:var(--violet);box-shadow:0 0 0 1px rgba(181,140,255,.15),0 0 22px rgba(181,140,255,.12)}
.vsthd{display:flex;gap:16px;align-items:center;margin-bottom:14px}
.vsthd .vico{border-color:var(--violet);color:var(--violet);box-shadow:0 0 14px rgba(181,140,255,.3)}
.vsthd .hint{margin:2px 0 0}
#sec-vst .vstslot{position:relative;display:flex;flex-wrap:wrap;gap:10px 14px;align-items:center;background:rgba(33,26,56,.7);border:1px solid var(--border);border-radius:14px;padding:12px 14px;margin-bottom:10px}
#sec-vst .vstslot.st-ok:not(.off){border-color:var(--cyan);box-shadow:0 0 12px rgba(33,230,209,.18)}
#sec-vst .vstslot.st-empty{background:transparent;border:1.5px dashed var(--input)}
#sec-vst .vstslot.st-error{border-color:var(--danger)}
#sec-vst .vsthead{flex:1 1 100%;display:flex;gap:12px;align-items:center}
#sec-vst .vstnum{flex:0 0 auto;width:36px;height:36px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;border:2px solid var(--violet);color:var(--violet);font-weight:700;font-size:16px}
#sec-vst .vstslot.st-ok:not(.off) .vstnum{border-color:var(--cyan);color:var(--cyan)}
#sec-vst .vstt{flex:1 1 auto;min-width:0}
#sec-vst .vstslot h3{font-size:16px;line-height:22px}
#sec-vst .vstslot .sub{margin:0}
#sec-vst .vstslot .bar{flex:1 1 100%;gap:8px}
#sec-vst .vstslot .bar .btn{min-height:40px;font-size:13px;padding:2px 14px;border-radius:10px}
#sec-vst .vstslot .bar .btn.chip{border-radius:999px;border:1.5px solid var(--input);background:transparent;color:var(--muted)}
#sec-vst .vstslot .bar .btn.chip[aria-pressed=true]{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1)}
#sec-vst .vstslot .bar select{min-height:40px;border-radius:10px;font-size:14px;flex:1 1 220px}
#sec-vst .vsthead .btn.marche{flex:0 0 auto;min-height:40px;font-size:13px}
#sec-vst .vstslot.off .vstt h3,#sec-vst .vstslot.off .vstt .sub{opacity:.7}
#sec-vst .vstparams{flex:1 1 100%;display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:8px 24px;margin-top:4px;padding-top:12px;border-top:1px solid var(--border)}
#sec-vst .vstparam{grid-template-columns:minmax(70px,110px) minmax(0,1fr) minmax(52px,84px)}
#sec-vst .vstparam span{font-family:ui-monospace,monospace;font-size:12px;color:var(--text)}
#sec-vst .vstslot .warn,#sec-vst .vstslot .err{flex:1 1 100%;margin:0}
@media (max-width:760px){#sec-vst .vstparams{grid-template-columns:minmax(0,1fr)}.vsthd .vico{width:48px;height:48px}}

.routerow{display:flex;flex-wrap:wrap;gap:8px;margin-top:10px}.routerow[hidden]{display:none}
.vodhelp{margin-top:18px;border-top:1px solid var(--border);padding-top:14px}.vodhelp h3{margin:0 0 6px}.vodsteps{padding-left:20px}.vodsteps li{margin-bottom:6px}
.whybtn{width:100%;min-height:40px;margin-top:8px;border-radius:10px;border:1.5px solid var(--violet);background:transparent;color:var(--violet);font-weight:600;font-size:13px;line-height:16px}
.whyrow{margin:0 0 16px;max-width:360px}
.profsel{min-height:40px;font-size:14px}
.duckcard>summary{display:flex;align-items:center;gap:8px}.duckstate{font-weight:400}.ducklive{margin-left:auto;color:var(--cyan);font-size:12px}
.duckcard .hint{margin:8px 0 6px}
.ducklist{display:flex;flex-wrap:wrap;gap:6px;margin-bottom:8px}.ducklist .duckchip{min-height:32px;padding:0 10px;font-size:12px;max-width:100%;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}.ducklist .duckchip.on{border-color:var(--cyan);color:var(--cyan)}
.profrow{display:flex;flex-wrap:wrap;align-items:center;justify-content:space-between;gap:10px;padding:12px 0;border-top:1px solid var(--border)}.profname{min-width:0;flex:1 1 140px}.profname b{display:block;font-size:16px;overflow-wrap:anywhere}.profname small{color:var(--cyan);font-size:12px}
.profrow .btnrow{margin:0;flex-wrap:wrap}.profrow .btn{min-height:40px}.profrow .btn.primary{min-height:40px;padding:0 16px}
.profnew{display:flex;flex-wrap:wrap;gap:10px;padding-top:14px;border-top:1px solid var(--border)}.profnew input{flex:1 1 220px;width:auto}
.sr-file{position:absolute;width:1px;height:1px;opacity:0;pointer-events:none}
.diagsay{font-size:18px;font-weight:600;margin:0 0 12px}.diagmeter{height:12px}.diagcount{color:var(--text)}
.diagitem{border:1px solid var(--border);border-left-width:4px;border-radius:10px;padding:12px 14px;margin-bottom:10px;background:var(--surface2)}.diagitem.bad{border-left-color:var(--danger)}.diagitem.warn{border-left-color:var(--warn)}.diagitem.ok{border-left-color:var(--ok)}
.diagitem b{display:block;font-size:15px}.diagitem .txt{display:block;color:var(--muted);font-size:13px;line-height:18px;margin-top:4px}.diagitem .diagfix{margin-top:10px;min-height:36px;border-radius:8px}
.routerow .lab{flex:0 0 100%;font-size:12px;color:var(--muted)}
.routerow .routebtn{flex:1 1 0;min-width:0;justify-content:center;min-height:40px;padding:0 10px;font-weight:600;font-size:14px}.routerow .routebtn[hidden]{display:none}.routerow.three{gap:4px}.routerow.three .routebtn{padding:0 2px;font-size:12px}.routerow.three .routebtn.on::before{margin-right:2px;font-size:12px}
.routerow .routebtn.on::before{display:inline-block;content:"✓";width:auto;height:auto;border-radius:0;background:none;box-shadow:none;margin:0 6px 0 0;vertical-align:baseline;font-size:14px;line-height:1}
.volcard{margin-top:10px}.volh{margin:0 0 6px;font-size:13px;line-height:18px;font-weight:600;color:var(--muted)}
.volrow{display:flex;align-items:center;gap:8px}.volrow .vlab{flex:0 0 52px;font-size:13px;color:var(--text)}.volrow input[type=range]{flex:1;min-width:0}.volrow .val{flex:0 0 58px;text-align:right;font-size:12px;color:var(--muted)}
.hbrow{display:flex;align-items:center;gap:8px}.hbrow .vlab{flex:0 0 52px;font-size:13px;color:var(--text)}.hbrow input[type=range]{flex:1;min-width:0}.hbrow .val{flex:0 0 58px;text-align:right;font-size:12px;color:var(--muted)}.hbcard>summary{cursor:pointer;margin:0;list-style:none}.hbcard>summary::-webkit-details-marker{display:none}.hbcard>summary::after{content:'›';float:right;font-size:16px;transition:transform .15s}.hbcard[open]>summary{margin-bottom:8px}.hbcard[open]>summary::after{transform:rotate(90deg)}.hbcard>summary:focus-visible{outline:2px solid var(--focus,var(--accent));outline-offset:3px;border-radius:4px}.hbtog{width:100%;margin:8px 0 4px;text-align:left}.btn.hbtog.on{background:rgba(33,230,209,.12);border-color:var(--cyan);color:var(--cyan);font-weight:600}.hbtog:first-of-type{margin-top:0}

.wizpanel{width:min(600px,100%);overflow:auto}
.wizstep{margin:0;font-size:13px;color:var(--muted)}
.wiztxt{margin:0;font-size:15px;line-height:22px;color:var(--text)}
.wizcards{display:grid;grid-template-columns:repeat(3,1fr);gap:10px}
.wizcard{display:flex;flex-direction:column;align-items:center;text-align:center;gap:6px;padding:14px 8px;border-radius:14px;border:1px solid var(--border);background:var(--surface2);color:var(--cyan)}
.wizcard b{color:var(--text);font-size:15px}.wizcard small{color:var(--muted);font-size:13px;line-height:17px}
.wizmeter{display:flex;flex-direction:column;gap:6px}.wizmeter .hm{flex:none;height:14px}.wizsub{font-size:13px;color:var(--muted)}
.wizwarn{margin:0;padding:10px 12px;border-radius:12px;border:1px solid var(--warn);background:rgba(255,194,71,.1);color:var(--text);font-size:14px;line-height:20px}
.wizok{margin:0;padding:10px 12px;border-radius:12px;border:1px solid var(--ok);background:rgba(61,220,151,.1);color:var(--text);font-size:14px;line-height:20px}
.cablehelp{display:flex;flex-direction:column;gap:6px;padding:12px;border-radius:12px;border:1px solid var(--violet);background:rgba(123,47,247,.12);color:var(--text);font-size:14px;line-height:20px}.cablehelp p{margin:0}.cablehelp b{font-size:15px}a.btn{display:inline-flex;align-items:center;text-decoration:none;color:inherit}
.wizerr{margin:0;color:var(--danger);font-size:14px}.wizerr:empty{display:none}
.wizsum{display:grid;gap:8px}
.wizfoot{display:flex;flex-wrap:wrap;gap:10px;justify-content:flex-end;margin-top:4px}.wizfoot .btn{min-height:44px}
.wizfoot #wiz-skip,.wizfoot #tour-quit{margin-right:auto}
.tourwrap{position:fixed;inset:0;z-index:100}.tourwrap.dim{background:rgba(13,10,24,.82)}
.tourhole{position:fixed;display:none;border-radius:14px;border:2px solid var(--accent);box-shadow:0 0 0 100vmax rgba(13,10,24,.82),0 0 18px rgba(255,46,154,.6);pointer-events:none}
.tourpop{position:fixed;width:min(390px,calc(100vw - 16px));display:flex;flex-direction:column;gap:10px;padding:16px;border-radius:16px;background:var(--surface);border:1px solid var(--violet);box-shadow:0 12px 40px rgba(0,0,0,.55)}
.tourpop h2{margin:0;font-size:18px;line-height:24px}
.tourpop .wizfoot{flex-wrap:nowrap}.tourpop .wizfoot .btn{padding:0 12px;white-space:nowrap}
.tourpop.sheet{left:8px;right:8px;bottom:8px;top:auto;width:auto}
@media (max-width:640px){.wizcards{grid-template-columns:1fr}.wizcard{flex-direction:row;text-align:left;justify-content:flex-start;padding:10px 14px}}

/* soundboard 0.38 : pads colorés, barre de progression, volume, ajout de sons */
.padhead{display:flex;flex-wrap:wrap;align-items:center;gap:12px;margin-bottom:14px}.padhead .hint{flex:1 1 260px;margin:0}
#sec-pads.drop{outline:2px dashed var(--cyan);outline-offset:4px;border-radius:16px}
.padstatus{margin:0 0 12px;padding:10px 14px;border-radius:10px;border:1px solid var(--border);background:var(--surface2);color:var(--text);font-size:14px;line-height:20px}.padstatus.bad{border-color:var(--danger)}
.pad.c0{--pc:var(--accent)}.pad.c1{--pc:var(--cyan)}.pad.c2{--pc:#8B7BFF}.pad.c3{--pc:var(--ok)}.pad.c4{--pc:var(--warn)}.pad.c5{--pc:#FF8A5C}
.pad .go .ini{color:#12060D}.pad.c2 .go .ini{color:#12060D;background:var(--pc)}
.pad .pbar{display:block;height:6px;border-radius:3px;background:rgba(255,255,255,.1);overflow:hidden}.pad .pbar i{display:block;height:100%;width:0;background:var(--pc);border-radius:3px}
.pad .dest{display:flex;gap:6px;flex-wrap:nowrap}.pad .dest .btn.sw{flex:1 1 0;min-height:56px;min-width:0;grid-template-columns:auto 1fr;gap:6px 5px;padding:8px 7px;font-size:12px}
.pad .btn.sw[aria-pressed=true]{border-color:var(--pc);color:var(--text);box-shadow:inset 0 0 10px color-mix(in srgb,var(--pc) 25%,transparent)}
.pad .padvol{display:flex;align-items:center;gap:10px}.pad .padvol input[type=range]{flex:1 1 90px;min-width:70px}.pad .padvol .vl{color:var(--muted);font-size:13px}.pad .padvol .vt{min-width:52px;text-align:right;font-size:13px;color:var(--text);font-variant-numeric:tabular-nums}
.btn.loopbtn{min-height:32px;padding:0 12px;font-size:13px;border-radius:8px}.btn.loopbtn[aria-pressed=true]{border-color:var(--cyan);color:var(--cyan)}
.pad .padfoot{display:flex;align-items:center;justify-content:space-between;gap:8px;min-height:36px}.pad .pfsub{display:flex;flex-wrap:wrap;align-items:center;gap:8px;min-width:0}.pad .padfoot:not(.editing) .pfsub{flex-wrap:nowrap}.pad .padfoot.editing{display:block}.pad .padfoot.editing .loopbtn{display:none}.pad .padfoot .ask{flex:1 1 100%;font-size:13px;line-height:18px;color:var(--text)}
.btn.sm{min-height:32px;padding:0 12px;font-size:13px;border-radius:8px}.btn.sm.danger{border-color:var(--danger);color:var(--danger)}
.pad .renin{flex:1 1 120px;min-width:0;min-height:32px;padding:0 10px;border-radius:8px;border:1px solid var(--input);background:var(--surface);color:var(--text);font:inherit;font-size:14px}
.padempty{padding:28px;text-align:center;font-size:15px}
/* ---- finition épurée (0.44) : pas de halos, bordures fines, une couleur d'accent par zone, plus d'air ---- */
.rb[aria-current=page],.top .views .btn[aria-pressed=true],.btn.primary,.btn.pinkout:hover,.sico,.sico.violet,.sico.cyan,.vico,.t-cyan .vico,.t-violet .vico,.t-blue .vico,.btn.marche.on,.matrix .btn.on,.fxchip.on,.fxnode.pink .fxchip.on,.fxnode.violet .fxchip.on,.btn.settab[aria-selected=true],.chan .fx .btn.on,.chan .vtiles .btn[aria-pressed=true],.chan .vtiles .btn.on,.appico.dev[data-glyph=mic],.vsthd .vico,#sec-vst .vstslot.st-ok:not(.off),.addtile:hover,.addrow .btn:hover,.mutebtn.cutall,.btn.stopall,.pad.playing .go,#sec-vst.vmodsec,.vmod:not(:last-child)::after,.vmodsec:not(:last-child)::after,.fxnode:not(:last-child)::after,.vf2 .tick.z,.vf2 input::-webkit-slider-runnable-track,#auto-toggle[aria-pressed=true]::before,.btn.tgl[aria-checked=true] .knob,.rb[aria-current=page]::before{box-shadow:none}
input[type=range]::-webkit-slider-thumb{box-shadow:0 1px 4px rgba(0,0,0,.55)}
.chan .vf input::-webkit-slider-thumb,.vf2 input::-webkit-slider-thumb{box-shadow:0 2px 6px rgba(0,0,0,.5)}
.card{border-color:rgba(255,255,255,.07)}
.chan{border:1px solid rgba(255,255,255,.07);background:var(--surface)}
.vmod,.vmodsec{border-color:rgba(255,255,255,.07)}
.sico,.vico,.appico.dev{border-width:1.5px}
.vico,.sico{background:rgba(255,255,255,.03)}
.rb[aria-current=page]{background:rgba(255,46,154,.12)}
.rb[aria-current=page]::before{width:3px}
.top .views .btn[aria-pressed=true]{background:rgba(255,46,154,.22);color:var(--text)}
.btn.primary{box-shadow:none}
.btn.pinkout{border:1px solid var(--input);color:var(--text);font-weight:600}
.btn.pinkout:hover{border-color:var(--accent);color:var(--accent);background:rgba(255,46,154,.08)}
.hint{color:var(--muted);max-width:74ch}
.ptitle{font-size:30px;line-height:38px;font-weight:600}
.health .hl{font-size:12px;line-height:17px;color:var(--muted);opacity:.85}
.mutebtn{font-weight:500}
.dockbody .volcard>h3,.dockbody .volcard>summary{font-size:13px;font-weight:600;color:var(--muted)}
.kv{white-space:nowrap}
.brand{display:flex;flex-direction:column;justify-content:center;gap:0;flex:0 0 auto}
.brand .logo{margin-right:0}
.tagline{margin:-3px 0 0 48px;font-size:12px;line-height:14px;color:var(--muted);letter-spacing:.01em;white-space:nowrap}
@media (max-width:640px){.tagline{margin-left:44px}}
/* ---- écran d'ouverture : logo, slogan et petite table de mixage qui s'anime (0.48) ---- */
#splash{position:fixed;inset:0;z-index:9999;background:var(--bg);display:flex;align-items:center;justify-content:center;opacity:1;transition:opacity .4s ease}
#splash.out{opacity:0;pointer-events:none}
.spin{display:flex;flex-direction:column;align-items:center;gap:14px}
.spin svg{opacity:0;transform:translateY(8px) scale(.94);animation:splogo .6s ease-out .1s forwards}
.spword{font-size:44px;line-height:48px;font-weight:700;letter-spacing:-.01em;color:var(--text);opacity:0;animation:spfade .5s ease-out .35s forwards}
.spmix{display:flex;gap:18px;align-items:flex-end;height:110px;margin-top:10px;opacity:0;animation:spfade .4s ease-out .5s forwards}
.spch{position:relative;width:18px;height:110px;display:block}
.spgr{position:absolute;left:7px;top:0;bottom:0;width:4px;border-radius:2px;background:var(--border)}
.spm{position:absolute;left:-5px;bottom:0;width:4px;height:100%;border-radius:2px;background:var(--cyan);transform-origin:bottom;transform:scaleY(.1);animation:spmeter 2s ease-in-out .6s forwards}
.spcap{position:absolute;left:0;width:18px;height:10px;border-radius:3px;background:var(--text);bottom:5%;animation:spcap 2s ease-in-out .6s forwards}
.spch:nth-child(odd) .spm{background:var(--accent)}
.spch:nth-child(3n) .spm{background:var(--violet)}
.spch:nth-child(1){--a:0.2;--b:0.72;--c:0.35;--d:0.58}
.spch:nth-child(2){--a:0.6;--b:0.25;--c:0.78;--d:0.44}
.spch:nth-child(3){--a:0.35;--b:0.85;--c:0.48;--d:0.7}
.spch:nth-child(4){--a:0.8;--b:0.4;--c:0.2;--d:0.52}
.spch:nth-child(5){--a:0.45;--b:0.68;--c:0.88;--d:0.4}
.spch:nth-child(6){--a:0.25;--b:0.55;--c:0.32;--d:0.62}
.spslog{margin:6px 0 0;font-size:16px;line-height:22px;color:var(--muted);opacity:0;animation:spfade .6s ease-out 1.3s forwards}
@keyframes splogo{to{opacity:1;transform:none}}
@keyframes spfade{to{opacity:1}}
@keyframes spcap{0%{bottom:5%}30%{bottom:calc(var(--a) * 88%)}55%{bottom:calc(var(--b) * 88%)}78%{bottom:calc(var(--c) * 88%)}100%{bottom:calc(var(--d) * 88%)}}
@keyframes spmeter{0%{transform:scaleY(.1)}30%{transform:scaleY(calc(var(--a) * .9 + .05))}55%{transform:scaleY(calc(var(--b) * .9 + .05))}78%{transform:scaleY(calc(var(--c) * .9 + .05))}100%{transform:scaleY(calc(var(--d) * .9 + .05))}}
@media (prefers-reduced-motion:reduce){.spin svg,.spword,.spmix,.spslog{animation:none;opacity:1;transform:none}.spcap,.spm{animation:none}.spcap{bottom:calc(var(--d) * 88%)}.spm{transform:scaleY(calc(var(--d) * .9 + .05))}}
.langsw{display:inline-flex;align-items:center;gap:8px;min-height:36px;padding:0 4px;background:none;border:0;color:var(--muted);font:inherit;font-weight:600;cursor:pointer;flex:none}
.langsw i{position:relative;width:34px;height:20px;border-radius:10px;background:var(--surface2);border:1px solid var(--input);box-sizing:border-box}
.langsw i::after{content:"";position:absolute;top:2px;left:2px;width:14px;height:14px;border-radius:50%;background:var(--text);transition:transform .15s}
.langsw[aria-pressed=true]{color:var(--text)}.langsw[aria-pressed=true] i{background:var(--accent);border-color:var(--accent)}.langsw[aria-pressed=true] i::after{transform:translateX(14px)}
.langsw:focus-visible{outline:2px solid var(--cyan);outline-offset:2px;border-radius:6px}
@media (max-width:800px){header.top{gap:10px}.top .views .btn{padding:4px 11px;font-size:14px}}
@media (max-width:800px) and (min-width:641px){.langsw span{font-size:0}.langsw span::after{content:"EN";font-size:14px}}

/* v0.66 : fenêtre « Quoi de neuf » et nouvelle version, au premier plan sur fond flou */
.newswrap{position:fixed;inset:0;z-index:95;display:flex;align-items:center;justify-content:center;padding:16px;background:rgba(13,10,24,.55);-webkit-backdrop-filter:blur(14px);backdrop-filter:blur(14px);animation:newsin .25s ease}
.newspanel{width:min(580px,100%);max-height:calc(100vh - 32px);display:flex;flex-direction:column;border-radius:22px;background:var(--surface);border:1px solid var(--border);box-shadow:0 24px 70px rgba(0,0,0,.6),0 0 0 1px rgba(255,46,154,.12),0 0 40px rgba(181,140,255,.16);overflow:hidden;animation:newsup .3s ease}
.newshead{padding:22px 24px 16px;border-bottom:1px solid var(--border);background:linear-gradient(135deg,rgba(255,46,154,.16),rgba(181,140,255,.08) 55%,rgba(33,230,209,.1))}
.newshead .kicker{margin:0 0 6px;font-size:12px;line-height:16px;font-weight:700;letter-spacing:.08em;text-transform:uppercase;color:var(--cyan)}
.newshead h2{margin:0;font-size:24px;line-height:30px}
.newshead p{margin:6px 0 0;font-size:14px;line-height:20px;color:var(--muted)}
.newslist{overflow-y:auto;padding:6px 24px;min-height:0}
.newsver{margin:16px 0 0;font-size:13px;line-height:18px;font-weight:700;color:var(--muted)}
.newsitem{display:flex;gap:14px;align-items:flex-start;padding:14px 0;border-bottom:1px solid var(--border)}
.newsitem:last-child{border-bottom:0}
.newstag{flex:0 0 96px;text-align:center;padding:3px 0;border-radius:999px;border:1px solid var(--cyan);color:var(--cyan);font-size:12px;line-height:16px;font-weight:700}
.newstag.fix{border-color:var(--accent);color:var(--accent)}.newstag.better{border-color:var(--violet);color:var(--violet)}
.newsitem b{display:block;font-size:16px;line-height:22px}
.newsitem span.txt{display:block;margin-top:2px;font-size:14px;line-height:20px;color:var(--muted)}
.newsfoot{display:flex;flex-wrap:wrap;gap:10px;justify-content:flex-end;align-items:center;padding:14px 24px 18px;border-top:1px solid var(--border)}
.newsfoot .btn{min-height:44px;border-radius:12px;padding:0 22px;font-weight:600}
.newsfoot a.btn{display:inline-flex;align-items:center;justify-content:center;text-decoration:none;color:var(--text)}
.newsfoot a.btn.news-main{color:var(--on-accent)}
.newsfoot .upmsg{flex:1 0 100%;margin:0;font-size:14px;line-height:20px;color:var(--muted)}
.newsfoot .upmsg:focus{outline:none}
.donemark{display:flex;align-items:center;justify-content:center;width:52px;height:52px;margin:0 0 12px;border-radius:50%;background:var(--cyan);color:var(--on-cyan);font-size:30px;font-weight:700;box-shadow:0 0 24px rgba(33,230,209,.45)}
.upscreen{position:fixed;inset:0;z-index:98;display:flex;overflow:auto;padding:16px;background:var(--bg)}
.upbox{margin:auto;width:min(420px,100%);display:flex;flex-direction:column;align-items:center;gap:16px;text-align:center}
.upbox:focus{outline:none}
.upbox h2{margin:0;font-size:26px;line-height:32px}
.upbox .upmsg{margin:0;font-size:15px;line-height:22px;color:var(--text);min-height:22px}
.uphint{margin:0;font-size:14px;line-height:20px;color:var(--muted)}
.upwait{display:flex;gap:8px;align-items:center;height:56px}
.upwait i{width:8px;height:56px;border-radius:999px;background:var(--cyan);transform:scaleY(.3);animation:upwave 1s ease-in-out infinite}
.upwait i:nth-child(2){animation-delay:.12s;background:var(--violet)}.upwait i:nth-child(3){animation-delay:.24s;background:var(--accent)}.upwait i:nth-child(4){animation-delay:.36s;background:var(--violet)}.upwait i:nth-child(5){animation-delay:.48s}
@keyframes upwave{50%{transform:scaleY(1)}}
.upsteps{list-style:none;margin:0;padding:0;width:100%;text-align:left;border:1px solid var(--border);border-radius:16px;background:var(--surface)}
.upsteps li{display:flex;align-items:center;gap:12px;padding:12px 16px;color:var(--muted)}
.upsteps li+li{border-top:1px solid var(--border)}
.upsteps li i{flex:0 0 18px;height:18px;border-radius:50%;border:2px solid var(--border)}
.upsteps li.now{color:var(--text);font-weight:600}
.upsteps li.now i{border-color:var(--cyan);border-right-color:transparent;animation:upspin .8s linear infinite}
.upsteps li.done{color:var(--text)}
.upsteps li.done i{border-color:var(--cyan);background:var(--cyan)}
.upst{margin-left:auto;font-size:12px;font-weight:400;color:var(--muted)}
@keyframes upspin{to{transform:rotate(360deg)}}
.upbar:indeterminate{background:linear-gradient(90deg,var(--border) 0 35%,var(--cyan) 50%,var(--border) 65% 100%);background-size:200% 100%;animation:upslide 1.2s linear infinite}
.upbar:indeterminate::-webkit-progress-bar{background:transparent}
@keyframes upslide{from{background-position:100% 0}to{background-position:-100% 0}}
.upbar{flex:0 0 auto;width:100%;height:8px;border:0;border-radius:999px;overflow:hidden;background:var(--border);-webkit-appearance:none;appearance:none}
.upbar::-webkit-progress-bar{background:var(--border)}
.upbar::-webkit-progress-value{background:var(--cyan)}
.upbar::-moz-progress-bar{background:var(--cyan)}
.newsfoot .btn.news-main{background:var(--accent);border-color:var(--accent);color:var(--on-accent);box-shadow:0 0 18px rgba(255,46,154,.45)}
.btn.updbtn{margin-left:auto;border-color:var(--cyan);color:var(--cyan);border-radius:999px;font-weight:600;white-space:nowrap}
.btn.updbtn[hidden]{display:none}
.btn.updbtn~.views{margin-left:0}
@keyframes newsin{from{opacity:0}to{opacity:1}}
@keyframes newsup{from{transform:translateY(14px)}to{transform:none}}
@media (max-width:640px){.newsitem{flex-direction:column;gap:6px}.newstag{flex:none;width:96px}.newsfoot .btn{flex:1 1 100%;justify-content:center}.btn.updbtn{margin-left:0;order:3}}
</style>
</head>
<body>
<div id="splash" aria-hidden="true"><div class="spin"><svg viewBox="4 -10 224 224" width="90" height="90" aria-hidden="true" focusable="false"><g fill="none" stroke-linecap="round" stroke-linejoin="round"><path d="M52.4 181.6L43.9 190.1" stroke="#21E6D1" stroke-width="7"/><path d="M32.9 152.4L21.8 157.0" stroke="#21E6D1" stroke-width="7"/><path d="M26.0 118.0L14.0 118.0" stroke="#21E6D1" stroke-width="7"/><path d="M32.9 83.6L21.8 79.0" stroke="#21E6D1" stroke-width="7"/><path d="M52.4 54.4L43.9 45.9" stroke="#21E6D1" stroke-width="7"/><path d="M81.6 34.9L77.0 23.8" stroke="#21E6D1" stroke-width="7"/><path d="M116.0 28.0L116.0 16.0" stroke="#21E6D1" stroke-width="7"/><path d="M150.4 34.9L155.0 23.8" stroke="#21E6D1" stroke-width="7"/><path d="M179.6 54.4L188.1 45.9" stroke="#21E6D1" stroke-width="7"/><path d="M199.1 83.6L210.2 79.0" stroke="#4A3B73" stroke-width="7"/><path d="M206.0 118.0L218.0 118.0" stroke="#4A3B73" stroke-width="7"/><circle cx="116" cy="118" r="62" stroke="#F3F0FA" stroke-width="24"/><path d="M116 118L140.0 94.0" stroke="#21E6D1" stroke-width="20"/><path d="M140 138L190 172" stroke="#FF2E9A" stroke-width="24"/></g></svg><div class="spword">Soriq</div><div class="spmix"><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span></div><p class="spslog">Chaque voix à sa place.</p></div></div>
<header class="top">
  <div class="brand"><div class="logo"><svg viewBox="28 20 188 188" width="36" height="36" aria-hidden="true" focusable="false"><g fill="none" stroke-linecap="round" stroke-linejoin="round"><circle cx="116" cy="118" r="62" stroke="#F3F0FA" stroke-width="24"/><path d="M116 118L146 80" stroke="#21E6D1" stroke-width="20"/><path d="M140 138L190 172" stroke="#FF2E9A" stroke-width="24"/></g><circle cx="150" cy="76" r="14" fill="#21E6D1"/></svg><span>Soriq</span></div><p class="tagline">Chaque voix à sa place.</p></div>
  <div class="engine"><button type="button" class="chipbtn" id="engine-btn" aria-haspopup="true" aria-expanded="false" aria-controls="engine-menu" title="Dépannage : redémarrer l'audio ou le moteur"><span class="chip" id="conn" role="status">Connexion…</span></button>
  <div class="menu" id="engine-menu" hidden>
  <div class="restart" id="restart-box"><button type="button" class="btn" id="audio-btn" title="À utiliser quand ça grésille ou que la voix a du retard : ferme puis rouvre les flux audio (micro, casque, vocal, live), sans relancer le programme ni recharger la page">Redémarrer l'audio</button><span class="hint nomargin" id="audio-note" role="status" hidden></span><button type="button" class="btn" id="restart-btn" title="Plus long : tout le moteur est arrêté puis relancé, la page se recharge. À utiliser si « Redémarrer l'audio » ne suffit pas">Redémarrer le moteur</button><span id="restart-ask" hidden><span class="hint nomargin">Tout le moteur se relance et la page se recharge. Tes réglages et tes pistes sont gardés.</span><button type="button" class="btn warn" id="restart-yes">Redémarrer maintenant</button><button type="button" class="btn" id="restart-no">Annuler</button></span></div>
  </div></div>
  <span class="spacer"></span>
  <button type="button" class="btn updbtn" id="upd-btn" hidden></button>
  <div class="views" id="viewsw" role="group" aria-label="Choix de la vue"><button type="button" class="btn" id="tab-simple" aria-pressed="true">Vue Simple</button><button type="button" class="btn" id="tab-adv" aria-pressed="false">Vue Avancée</button></div>
  <button type="button" class="langsw" id="lang-btn" aria-pressed="false" lang="en" title="Lire Soriq en anglais"><span>English</span><i aria-hidden="true"></i></button>
</header>
<div class="shell">
<nav class="rail" id="rail" aria-label="Pages"></nav>
<div class="stage">
<div class="lostbar" id="lostbar" role="alert" hidden></div>
<main id="view-simple" data-page="mixeur"><h2 class="ptitle">Mixeur</h2>
  <section class="flat" aria-label="Sources du mixeur"><p class="hint">Casque : ce que tu entends. Vocal : ce qui part vers Discord et ton live. « Part vers » choisit où. Les deux curseurs sont indépendants.</p><div id="sources"></div></section>
</main>
<main id="view-adv" class="adv" data-page="mixeur" hidden><h2 class="ptitle">Mixeur · Vue Avancée</h2>
  <section aria-labelledby="h-console"><h2 id="h-console">Table de mixage</h2><p class="hint">Une tranche par source. Glisse un curseur pour régler, double-clique pour revenir à 0 dB. Le haut de l’échelle amplifie les sources trop faibles (jusqu’à +60 dB).</p><div class="console" id="adv-strips"></div><div class="eqdrawer" id="adv-eq" hidden></div></section>
  <section aria-labelledby="h-rack"><h2 id="h-rack">Effets, dans l’ordre du signal</h2><p class="hint">Les effets de ton micro, dans l’ordre. Clique pour allumer ou éteindre ; les réglages fins sont dans Voix.</p><div id="adv-rack"></div></section>
  </main>
<main id="page-voix" data-page="voix" hidden><h2 class="ptitle">Voix</h2><div class="vtabs" id="vtabs" role="tablist" aria-label="Sections de la page Voix" hidden></div><div id="voice-chain" class="vchain" data-tab="chain" role="tabpanel" aria-label="Chaîne de ta voix"></div><p class="hint" id="voice-empty" hidden>Aucun micro avec effets pour l’instant.</p><section id="sec-vst" aria-labelledby="h-vst" hidden><div class="vsthd"><span class="vico" aria-hidden="true"><svg viewBox="0 0 24 24" width="30" height="30" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M9 3v5M15 3v5M7 8h10v3a5 5 0 0 1-10 0zM12 16v5"/></svg></span><div><h2 id="h-vst" class="sub">Plugins VST3 sur le micro</h2><p class="hint">Jusqu’à 4 plugins sur ton micro, <b>avant l’écho et la réverb</b>. Pour le vocal et le live ; ton casque reste direct, sauf avec « Aussi dans mon casque ».</p></div></div>
  <div class="vstnote" id="vst-note" role="alert" hidden><span id="vst-note-t"></span><button type="button" class="btn" id="vst-note-ok">Compris</button></div>
  <div id="vst-slots"></div>
  <details id="vst-folders"><summary>Où chercher les plugins</summary><p class="hint">Soriq cherche dans les dossiers VST3 habituels. Ton plugin est ailleurs ? Ajoute son dossier.</p><div class="vstdirs" id="vst-dirs"></div>
  <div class="tools"><input type="text" id="vst-dir-in" aria-label="Chemin du dossier à ajouter" placeholder="C:\Chemin\vers\tes\plugins"><button type="button" class="btn" id="vst-dir-add">Ajouter ce dossier</button><button type="button" class="btn" id="vst-rescan">Actualiser la liste</button></div></details></section></main>
<main id="page-soundboard" data-page="soundboard" hidden><h2 class="ptitle">Soundboard</h2><section id="sec-pads" class="panel" aria-label="Soundboard"><div id="pad-head" class="padhead"><button id="pad-add" class="btn pinkout" type="button" hidden>Ajouter des sons</button><input id="pad-file" type="file" accept="audio/*,.wav,.mp3,.ogg,.m4a,.flac" multiple hidden aria-label="Choisir des fichiers audio"><button id="pad-stop" class="btn stopall" type="button" hidden><span class="sq" aria-hidden="true"></span>Tout arrêter</button><p id="pad-hint" class="hint">Clique un pad pour le jouer. Casque, Vocal et Live choisissent où il sort.</p></div><p id="pad-status" class="padstatus" role="status" hidden></p><div id="pads"></div></section></main>
<main id="page-sources" data-page="sources" hidden><h2 class="ptitle">Sources</h2><section id="sec-add" class="flat" aria-label="Ajouter une source"><p class="hint">Ajoute une application, un jeu ou un périphérique audio. Chaque source a ses propres réglages Casque et Vocal.</p>
  <div class="autobox" id="auto-box" hidden><div class="tools"><button type="button" class="btn" id="auto-toggle" aria-pressed="false">Ajouter automatiquement les applications qui jouent du son</button></div>
  <p class="hint" id="auto-help"></p><p class="hint" id="auto-limit" hidden>Limite atteinte (16 ajouts automatiques). Relance le moteur, ou ajoute à la main.</p>
  <div id="auto-ign-box" hidden><p class="hint" id="auto-ign-title">Retirées à la main : elles ne reviendront pas toutes seules.</p><div class="autoign" id="auto-ign" role="group" aria-label="Applications ignorées"></div></div></div>
  <div class="autobox" id="wait-box" hidden><p class="hint" id="wait-title">En attente : elles reviennent toutes seules, avec leurs réglages, dès que l’appli se lance.</p><div class="autoign" id="wait-list" role="group" aria-label="Pistes en attente"></div></div>
  <div class="views modes" role="group" aria-label="Type de source à ajouter"><button type="button" class="btn" id="add-app" aria-pressed="true">Application ou jeu</button><button type="button" class="btn" id="add-dev" aria-pressed="false">Périphérique audio</button></div>
  <div class="twocol"><div class="panel"><div class="phead"><h2 id="h-add" class="sub">Applications et jeux détectées</h2><button type="button" class="btn" id="add-refresh">Actualiser la liste</button></div><p class="hint" id="add-help"></p><div id="add-list" role="list" aria-label="Sources disponibles"></div></div>
  <div class="panel"><div class="phead"><h2 id="h-active" class="sub">Sources actives</h2></div><div id="active-list" role="list" aria-label="Sources actives"></div></div></div></section></main>

<main id="page-sante" data-page="sante" hidden><h2 class="ptitle">Santé</h2><section class="flat" aria-label="Santé audio"><p class="hint">Le temps de chaque cycle du moteur. Utile quand ça grésille ou que la voix a du retard.</p><div class="whyrow"><button type="button" class="btn whybtn" id="why-btn2">Pourquoi on ne m’entend pas ?</button></div><div id="health-slot"></div></section></main>
<main id="page-reglages" data-page="reglages" hidden><h2 class="ptitle">Réglages</h2><section class="flat" aria-label="Réglages"><div id="set-body"></div></section><div id="obs-home" hidden><section id="sec-obs" class="obs" aria-labelledby="h-obs"><h2 id="h-obs" class="sub">Dans ton logiciel de stream</h2><p class="hint" id="obs-intro">Ce que reçoit ton logiciel de stream, source par source.</p><div id="obs-body"></div></section></div></main>
</div>
<aside class="dock" id="dock" aria-labelledby="h-out"><div class="dockhead"><h2 id="h-out">Sorties</h2><button type="button" class="btn dockbtn" id="dock-toggle" aria-expanded="true" aria-controls="outs" aria-label="Replier le bloc Sorties">‹›</button></div><div class="dockbody" id="outs"></div></aside>
</div>
<div id="toast" role="alert"></div>
<script>
(function(){
'use strict';
var TOKEN=document.querySelector('meta[name="soriq-token"]').content;
var $=function(id){return document.getElementById(id)};
/* langue : le moteur sert la page française ou anglaise ; l’interrupteur enregistre le choix puis recharge */
var EN=document.documentElement.lang==='en';
$('lang-btn').setAttribute('aria-pressed',EN?'true':'false');
$('lang-btn').addEventListener('click',function(){send('POST','/v1/settings/lang',{v:EN?'fr':'en'}).then(function(){location.reload()}).catch(function(){})});
function h(tag,attrs,kids){var e=document.createElement(tag);if(attrs)for(var k in attrs){if(k==='text')e.textContent=attrs[k];else if(k==='class')e.className=attrs[k];else e.setAttribute(k,attrs[k]);}(kids||[]).forEach(function(c){if(c)e.appendChild(c)});return e}
function dbTxt(d){return d<=-90?'−∞ dBFS':d.toFixed(1).replace('.',',').replace('-','−')+' dBFS'}
function fmt(db){return (db>0?'+':'')+db.toFixed(1).replace('.',',').replace('-','−')}
function toDb(v){return v>1e-5?20*Math.log10(v):-99}
function pct(v){var d=toDb(v);return Math.max(0,Math.min(100,(d+60)/60*100))}
function setMeterDb(el,d){el.style.width=Math.max(0,Math.min(100,(d+60)/60*100)).toFixed(1)+'%';el.className=d>-3?'clip':d>-12?'warn':''}
function setMeter(el,v){setMeterDb(el,toDb(v))}
function srcDb(s){return s.level_db!==undefined?s.level_db:toDb(s.peak)}
var toastT=0;function toast(m,good){var t=$('toast');t.textContent=m;t.classList.toggle('ok',!!good);t.style.display='block';clearTimeout(toastT);toastT=setTimeout(function(){t.style.display='none'},3500)}

/* ---- API ---- */
var connOk=null;
function setConn(ok,msg){if(connOk===ok&&!msg)return;connOk=ok;var c=$('conn');c.textContent=msg||(ok?'Moteur connecté':'Moteur injoignable');c.className='chip '+(ok?'ok':'bad')}
var restarting=false;
function api(method,path,query,body){
  if(restarting&&path!=='/v1/engine/restart')return Promise.reject(new Error('restart'));
  var q='';if(query){q='?'+Object.keys(query).map(function(k){return encodeURIComponent(k)+'='+encodeURIComponent(query[k])}).join('&')}
  var init={method:method,headers:{'X-Soriq-Token':TOKEN},cache:'no-store',credentials:'omit'};if(body)init.body=body;
  return fetch(path+q,init).then(function(r){
    if(r.status===401){setConn(false,'Jeton invalide : recharge la page (F5)');throw new Error('401')}
    return r.json().then(function(j){if(!r.ok)throw new Error(j.error||('HTTP '+r.status));return j})});
}
function send(method,path,query){return api(method,path,query).catch(function(e){if(String(e.message)!=='401'&&String(e.message)!=='restart')toast('Refusé par le moteur : '+e.message);throw e})}

/* ---- sliders qui n'écrasent pas pendant qu'on les tient ---- */
var held=new Set();
function slider(o){ // {min,max,step,value,label,onInput}
  var i=h('input',{type:'range',min:o.min,max:o.max,step:o.step,'aria-label':o.label});i.value=o.value;
  var timer=0,last=null;
  function fill(){var mn=parseFloat(i.min),mx=parseFloat(i.max),f=mx>mn?(parseFloat(i.value)-mn)/(mx-mn):0;i.style.setProperty('--p',(Math.max(0,Math.min(1,f))*100).toFixed(1)+'%')}
  i.fill=fill;
  function flush(){timer=0;if(last!==null){var v=last;last=null;o.onInput(v)}}
  i.lastUser=0;i.addEventListener('input',function(){if(o.snap!==undefined&&Math.abs(parseFloat(i.value)-o.snapTo)<=o.snap)i.value=o.snapTo;fill();held.add(i);i.lastUser=Date.now();last=parseFloat(i.value);if(o.onLive)o.onLive(last);if(!timer)timer=setTimeout(flush,60)});
  var rel=function(){held.delete(i);if(timer){clearTimeout(timer);flush()}};
  i.addEventListener('change',rel);i.addEventListener('blur',rel);i.addEventListener('pointerup',function(){setTimeout(function(){held.delete(i)},300)});
  i.busy=function(){return held.has(i)||document.activeElement===i||Date.now()-i.lastUser<600};   // on laisse la main à l'utilisateur tant qu'il touche le curseur (et un instant après, le temps que le moteur applique)
  i.setValue=function(v){if(!i.busy()){i.value=v;fill()}};
  fill();return i}

/* ---- curseurs en dB sur une échelle commune : −60 → 0 dB sur les 2/3 du bas, 0 → +60 dB (gain) sur le tiers du haut ---- */
var POS_ZERO=480,POS_MAX=720,FDR_LEN=238,FDR_PAD=11;
function dbToPos(d){d=Math.max(-60,Math.min(60,d));return Math.round(d<=0?(d+60)*8:POS_ZERO+d*4)}
function posToDb(p){return p<=POS_ZERO?-60+p/8:(p-POS_ZERO)/4}
function dbFrac(d){d=Math.max(-60,Math.min(60,d));return d>=0?(1-d/60)/3:1/3+(2/3)*(-d/60)}   /* fraction de la hauteur, comptée depuis le haut */
function dbslider(o){ /* {label,onLive(db),onInput(db)} : le curseur interne va de 0 à 720, le texte lu par les lecteurs d'écran est en dB */
  var sl=slider({min:0,max:POS_MAX,step:4,value:POS_ZERO,label:o.label,snap:6,snapTo:POS_ZERO,
    onLive:function(p){var d=posToDb(p);sl.setAttribute('aria-valuetext',fmt(d)+' dB');if(o.onLive)o.onLive(d)},
    onInput:function(p){o.onInput(posToDb(p))}});
  sl.setDb=function(d){sl.setValue(dbToPos(d));if(!sl.busy())sl.setAttribute('aria-valuetext',fmt(d)+' dB')};
  sl.zero=function(){sl.value=POS_ZERO;sl.fill();sl.lastUser=Date.now();sl.setAttribute('aria-valuetext','0,0 dB')};
  sl.setAttribute('aria-valuetext','0,0 dB');
  return sl}
var FDR_LABELS=[60,30,0,-12,-24,-36,-48,-60];
function faderScale(){var sc=h('div',{class:'scale','aria-hidden':'true'});FDR_LABELS.forEach(function(v){var t=h('span',{text:(v>0?'+':'')+String(v).replace('-','−')});t.style.top=(FDR_PAD+dbFrac(v)*FDR_LEN)+'px';if(v>0)t.className='boost';sc.appendChild(t)});return sc}
function faderBox(sl){var box=h('div',{class:'vf vf2'});FDR_LABELS.concat([-6,-18,-30]).forEach(function(v){var t=h('i',{class:'tick'+(v===0?' z':'')});t.style.top=(FDR_PAD+dbFrac(v)*FDR_LEN)+'px';box.appendChild(t)});box.appendChild(sl);return box}
function setVM2(el,d){el.style.height=(Math.max(0,Math.min(60,d+60))/60*66.7).toFixed(1)+'%';el.className=d>-3?'clip':d>-12?'warn':''}
function kebab(s,sfx,host){
  var b=h('button',{class:'btn kebab',type:'button','aria-haspopup':'menu','aria-expanded':'false','aria-label':'Actions : '+s.name+sfx});b.appendChild(icon(['M12 5h.01','M12 12h.01','M12 19h.01'],22));
  var pop=h('div',{class:'popmenu',role:'menu'});pop.hidden=true;
  var sep=sfx?' — ':' ',acts=[renBtn(s,'Renommer'+sep+s.name+sfx,host)];if(s.removable)acts.push(rmBtn(s,'Retirer'+sep+s.name+sfx));
  function close(){pop.hidden=true;b.setAttribute('aria-expanded','false')}
  acts.forEach(function(a){a.setAttribute('role','menuitem');a.addEventListener('click',close);pop.appendChild(a)});
  b.addEventListener('click',function(e){e.stopPropagation();var open=pop.hidden;closeMenus();if(open){pop.hidden=false;b.setAttribute('aria-expanded','true');acts[0].focus()}});
  pop.addEventListener('keydown',function(e){if(e.key==='Escape'){close();b.focus()}});
  b.closeMenu=close;return h('div',{class:'kebabwrap'},[b,pop])}
function closeMenus(){Array.prototype.forEach.call(document.querySelectorAll('.kebab[aria-expanded=true]'),function(b){b.closeMenu()})}
document.addEventListener('click',function(e){if(!e.target.closest||!e.target.closest('.kebabwrap'))closeMenus()});

/* ---- sources ---- */
var cards=[],srcKey='';
var VOICE_TOGGLES=[['nr_on','Voix nette (IA)','retire les bruits, vocal et live seulement, +20 ms'],['gate_on','Anti-bruit','coupe le bruit entre les mots'],['eq_on','Voix claire','égaliseur 3 bandes'],['comp_on','Voix régulière','compresseur']];
/* préréglages : [nom, voice_on, hauteur (demi-tons), timbre (demi-tons)] — à juger à l’oreille */
var VOICE_PRESETS=[['Voix normale',0,0,0],['Femme',1,6,3],['Homme grave',1,-4,-1.5],['Homme très grave',1,-8,-3]];
/* [nom, taille, aigus adoucis, pré-délai (ms), quantité] */
var ROOMS=[['Petite pièce',20,60,0,20],['Salle',50,50,15,25],['Plaque',40,15,0,25],['Grand hall',80,45,30,28],['Cathédrale',100,35,60,30]];
/* [nom, délai (ms), répétitions (%), quantité (%), aigus adoucis (%)] */
var ECHOES=[['Slapback',120,15,30,40],['Classique',350,35,30,40],['Dub long',600,60,35,55]];
var FX_SLIDERS=[['nr_amount_pct','Force voix nette IA (%)',0,100,5],['voice_pitch_st','Voix : hauteur (demi-tons)',-12,12,.5],['voice_formant_st','Voix : timbre (demi-tons)',-6,6,.5],['reverb_mix_pct','Quantité de réverb (%)',0,100,5],['reverb_size_pct','Taille de la salle (%)',0,100,5],['reverb_damp_pct','Réverb : aigus adoucis (%)',0,100,5],['reverb_predelay_ms','Réverb : attente avant l’écho (ms)',0,200,5],['echo_time_ms','Écho : délai entre répétitions (ms)',20,1000,10],['echo_feedback_pct','Écho : nombre de répétitions (%)',0,90,5],['echo_mix_pct','Quantité d’écho (%)',0,100,5],['echo_damp_pct','Écho : aigus adoucis (%)',0,100,5],['gate_threshold_db','Seuil anti-bruit (dBFS)',-80,-10,1],['eq_low_db','Graves (dB)',-18,18,.5],['eq_mid_db','Médiums (dB)',-18,18,.5],['eq_high_db','Aigus (dB)',-18,18,.5],['comp_threshold_db','Seuil compresseur (dBFS)',-60,0,1],['comp_ratio','Force compresseur (:1)',1,20,.5],['comp_makeup_db','Gain compresseur (dB)',0,24,.5]];
function near(a,b){return typeof a==='number'&&Math.abs(a-b)<.01}
var KIND_TXT={app:'Application',device:'Périphérique'};
function removeSource(s){send('POST','/v1/sources/'+s.id+'/remove').then(function(){refreshNow();loadCandidates()}).catch(function(){})}
function titleOf(s){var t=h('h3',{text:s.name});if(KIND_TXT[s.kind])t.appendChild(h('span',{class:'kind',text:KIND_TXT[s.kind]}));return t}
/* logo de l'application : le moteur l'extrait des fichiers d'installation ; sans logo, une pastille avec la première lettre */
var iconP={};
function avatar(name,uri){
  var box=h('span',{class:'appico','aria-hidden':'true'});
  function letter(){var ch=Array.from(String(name).trim())[0]||'?';box.textContent=ch.toUpperCase();box.classList.add('ph','pc'+(ch.toUpperCase().charCodeAt(0)%5))}
  function show(u){box.textContent='';box.classList.remove('ph');var im=h('img',{src:u,alt:'',width:'24',height:'24'});im.addEventListener('error',letter);box.appendChild(im)}
  if(uri)show(uri);else letter();
  box.show=show;return box}
/* pictogrammes des périphériques : devinés d'après le nom d'origine (un micro renommé reste un micro) */
function circ(x,y,r){return 'M'+(x-r)+' '+y+'a'+r+' '+r+' 0 1 0 '+2*r+' 0a'+r+' '+r+' 0 1 0 '+(-2*r)+' 0z'}
var GLYPH={
  mic:['M12 3a3 3 0 0 0-3 3v6a3 3 0 0 0 6 0V6a3 3 0 0 0-3-3z','M5 11a7 7 0 0 0 14 0','M12 18v3','M9 21h6'],
  headset:['M4 14v-2a8 8 0 0 1 16 0v2','M4 14h3v5H4z','M17 14h3v5h-3z'],
  speaker:['M7 3h10v18H7z',circ(12,8,1.5),circ(12,15,3)],
  cable:['M9 3v5','M15 3v5','M7 8h10v4a5 5 0 0 1-10 0V8z','M12 17v4'],
  line:['M10 3h4v7h-4z','M8 10h8v3H8z','M12 13v8'],
  webcam:[circ(12,10,6),circ(12,10,2),'M8 21h8','M12 16v5'],
  monitor:['M3 5h18v11H3z','M8 20h8','M12 16v4'],
  card:['M3 7h18v10H3z','M7 11v2','M10 10v4','M13 9v6','M16 11v2'],
  wave:['M2 12h3l2-6 4 12 3-9 2 3h6'],
  pads:['M4 4h7v7H4z','M13 4h7v7h-7z','M4 13h7v7H4z','M13 13h7v7h-7z']};
var GLYPH_LABEL={mic:'micro',headset:'casque',speaker:'enceinte',cable:'câble virtuel',line:'entrée ligne',webcam:'webcam',monitor:'écran',card:'carte son',wave:'signal de test',pads:'soundboard'};
function glyphOf(name,kind){
  var n=String(name).toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g,'');
  if(/soundboard|pads?\b/.test(n))return 'pads';
  if(/\bbip\b|\btest\b|\btone\b|\bsinus/.test(n))return 'wave';
  if(/cable|vb-audio|voicemeeter|vaio|virtuel|virtual|loopback|mix stereo|stereo mix|melange stereo/.test(n))return 'cable';
  if(/webcam|camera|\bc9[12]0\b|brio/.test(n))return 'webcam';
  if(/headset|headphone|casque|ecouteur|earbud|earphone|airpods|arctis|cloud (alpha|ii|stinger)/.test(n))return 'headset';
  if(/\bmic\b|micro|fifine|yeti|snowball|\brode\b|shure|at2020|\bsc3\b|nt-usb|\bq2u\b/.test(n))return 'mic';
  if(/speaker|haut-parleur|enceinte|baffle|hp\b|monitor audio/.test(n))return 'speaker';
  if(/\bline\b|ligne|\baux\b|entree|input/.test(n))return 'line';
  if(/hdmi|displayport|nvidia high|\bdisplay\b|ecran|\btv\b|moniteur/.test(n))return 'monitor';
  return kind==='mic'?'mic':'card'}
window.soriqGlyph=glyphOf;   /* fonction pure, exposée pour les tests */
function glyphBox(name,kind){
  var g=glyphOf(name,kind),NS='http'+':'+'//www.w3.org/2000/svg',svg=document.createElementNS(NS,'svg');
  ['viewBox:0 0 24 24','width:18','height:18','fill:none','stroke:currentColor','stroke-width:1.8','stroke-linecap:round','stroke-linejoin:round','focusable:false'].forEach(function(kv){var i=kv.indexOf(':');svg.setAttribute(kv.slice(0,i),kv.slice(i+1))});
  GLYPH[g].forEach(function(d){var p=document.createElementNS(NS,'path');p.setAttribute('d',d);svg.appendChild(p)});
  var box=h('span',{class:'appico dev','aria-hidden':'true','data-glyph':g});box.appendChild(svg);return box}
function sourceIcon(s){
  if(s.kind!=='app')return glyphBox(s.orig_name||s.name,s.kind);
  var box=avatar(s.name,'');
  if(s.has_icon){if(!iconP[s.id])iconP[s.id]=api('GET','/v1/sources/'+s.id+'/icon').then(function(r){return r&&r.icon||''}).catch(function(){return ''});
    iconP[s.id].then(function(u){if(u)box.show(u)})}
  return box}
/* « joue sur un autre processus » : s.other = {key,name} (état du moteur) ; « Basculer » fait capter ce processus par la même piste, réglages intacts */
function otherNote(s){
  var t=h('span',{class:'otxt'}),b=h('button',{class:'btn',type:'button',text:'Basculer'}),el=h('div',{class:'othernote',role:'status'},[t,b]);el.hidden=true;var key='';
  b.addEventListener('click',function(){if(!key)return;b.disabled=true;send('POST','/v1/sources/'+s.id+'/switch',{key:key}).then(refreshNow).catch(function(){}).then(function(){b.disabled=false})});
  return {el:el,update:function(src){var o=src.other;if(!o||!o.key){el.hidden=true;key='';return}
    key=o.key;t.textContent='Le son passe maintenant par un autre processus de '+o.name+' : cette piste ne reçoit rien.';b.setAttribute('aria-label','Basculer '+src.name+' sur le processus qui joue');el.hidden=false}}}
function whoOf(s){var k=[],ic=sourceIcon(s);if(ic)k.push(ic);k.push(titleOf(s));if(s.kind==='app')k.push(h('span',{class:'offtag',text:'Programme fermé',title:'Le programme est fermé : la piste reste là avec ses réglages, et le son passe dès qu’il est relancé.'}));return h('div',{class:'who'},k)}
/* renommer : champ de saisie à la place du titre ; Entrée ou clic ailleurs valide, Échap annule */
var focusRn=null;
function restoreFocus(){if(focusRn===null)return;var el=document.querySelector((view==='adv'?'[data-adv-source="':'[data-source="')+focusRn+'"] .kebab');if(el){el.focus();focusRn=null}}
function startRename(s,host){
  var inp=h('input',{type:'text',class:'rn',maxlength:'48','aria-label':'Nouveau nom pour '+s.name,value:s.name}),fin=false;
  function back(){host.textContent='';var w=whoOf(s);while(w.firstChild)host.appendChild(w.firstChild)}
  function end(save){
    if(fin)return;var v=inp.value.trim();
    if(save&&v&&v!==s.name){
      if(new TextEncoder().encode(v).length>64){toast('Nom trop long : une quarantaine de caractères au maximum.');return}
      fin=true;focusRn=s.id;setTimeout(function(){focusRn=null},3000);
      send('POST','/v1/sources/'+s.id+'/rename',{name:v}).then(refreshNow).catch(function(){focusRn=null;back()})}
    else{fin=true;back();var b=host.parentNode.querySelector('.kebab');if(b&&!save)b.focus()}}
  inp.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();end(true)}else if(e.key==='Escape'){e.preventDefault();end(false)}});
  inp.addEventListener('blur',function(){end(true)});
  host.textContent='';host.appendChild(inp);inp.focus();inp.select()}
function renBtn(s,aria,host){var b=h('button',{class:'btn rm rnbtn',type:'button','aria-label':aria});b.appendChild(icon(['M4 20h4l10-10-4-4L4 16z','M13 7l4 4'],16));b.appendChild(h('span',{class:'t',text:'Renommer'}));b.addEventListener('click',function(){startRename(s,host)});return b}
function rmBtn(s,aria){var b=h('button',{class:'btn rm',type:'button','aria-label':aria});b.appendChild(icon(['M6 6l12 12','M18 6L6 18'],16));b.appendChild(h('span',{class:'t',text:'Retirer'}));b.addEventListener('click',function(){removeSource(s)});return b}
/* ---- égaliseur de piste (applications et périphériques) : 5 bandes, courbe calculée avec les mêmes formules que le moteur ---- */
var TEQ_BANDS=[['Basses',40,300,100],['Bas-médiums',100,800,250],['Médiums',400,3000,1000],['Présence',1500,8000,4000],['Aigus',4000,16000,10000]];
var TEQ_SR=48000,TEQ_MAX=12;
/* [nom, gains en dB des 5 bandes] : chaque préréglage remet aussi les fréquences par défaut et baisse le gain d’entrée de la moitié du plus gros boost (sinon ça sature) */
var TEQ_PRESETS=[['Plat',[0,0,0,0,0]],['Boost basses',[8,3,0,0,0]],['Basses + aigus',[6,1,-2,1,5]],['Voix claire',[-3,-1,2,4,1]],['Jeu / bruits de pas',[1,-3,0,5,2]],['Cinéma',[5,0,-1,2,4]],['Musique douce',[2,1,0,-2,-3]],['Comme avant : musique, jeu',[8,0,0,0,4],0],['Comme avant : alertes, sons Windows',[0,0,0,0,4],0]];
function presetPre(d){return d.length>2?d[2]:teqPre(d[1])}
function teqPre(g){return 0-Math.min(6,Math.round(Math.max(0,Math.max.apply(null,g)))/2)}
function teqCoef(i,hz,db){
  var b=TEQ_BANDS[i];hz=Math.min(Math.max(hz,b[1]),Math.min(b[2],TEQ_SR*.45));db=Math.min(Math.max(db,-TEQ_MAX),TEQ_MAX);
  var A=Math.pow(10,db/40),w=2*Math.PI*hz/TEQ_SR,c=Math.cos(w),sn=Math.sin(w),B0,B1,B2,A0,A1,A2,al,t;
  if(i===0||i===4){al=sn/Math.SQRT2;t=2*Math.sqrt(A)*al;
    if(i===0){B0=A*((A+1)-(A-1)*c+t);B1=2*A*((A-1)-(A+1)*c);B2=A*((A+1)-(A-1)*c-t);A0=(A+1)+(A-1)*c+t;A1=-2*((A-1)+(A+1)*c);A2=(A+1)+(A-1)*c-t}
    else{B0=A*((A+1)+(A-1)*c+t);B1=-2*A*((A-1)+(A+1)*c);B2=A*((A+1)+(A-1)*c-t);A0=(A+1)-(A-1)*c+t;A1=2*((A-1)-(A+1)*c);A2=(A+1)-(A-1)*c-t}}
  else{al=sn/2;B0=1+al*A;B1=-2*c;B2=1-al*A;A0=1+al/A;A1=-2*c;A2=1-al/A}
  return [B0/A0,B1/A0,B2/A0,A1/A0,A2/A0]}
function teqResp(db,hz,f){ /* réponse totale en dB à la fréquence f (Hz) */
  var w=2*Math.PI*f/TEQ_SR,c1=Math.cos(w),s1=Math.sin(w),c2=Math.cos(2*w),s2=Math.sin(2*w),tot=0;
  for(var i=0;i<5;i++){var k=teqCoef(i,hz[i],db[i]),nr=k[0]+k[1]*c1+k[2]*c2,ni=-(k[1]*s1+k[2]*s2),dr=1+k[3]*c1+k[4]*c2,di=-(k[3]*s1+k[4]*s2);tot+=10*Math.log(((nr*nr+ni*ni)/(dr*dr+di*di)))/Math.LN10}
  return tot}
window.soriqTeq=teqResp;
function hzTxt(f){return f>=1000?String(Math.round(f/10)/100).replace('.',',')+' kHz':Math.round(f)+' Hz'}
function hzPos(i,f){var b=TEQ_BANDS[i];return Math.round(1000*Math.log(Math.max(b[1],Math.min(b[2],f))/b[1])/Math.log(b[2]/b[1]))}
function hzOf(i,pos){var b=TEQ_BANDS[i];return Math.round(b[1]*Math.pow(b[2]/b[1],pos/1000))}
function buildTeq(s,adv){
  var id=s.id,t={st:{on:false,pre:0,db:[0,0,0,0,0],hz:[100,250,1000,4000,10000]},bands:[],fr:[],pre:[]},sfx=' — '+s.name+(adv?' (vue avancée)':'');
  function sendT(q){send('POST','/v1/sources/'+id+'/teq',q).catch(function(){})}
  var tog=h('button',{class:'btn',type:'button','aria-pressed':'false','aria-label':'Égaliseur, marche ou arrêt'+sfx,text:'Marche'});
  tog.addEventListener('click',function(){send('POST','/v1/sources/'+id+'/teq',{teq_on:'toggle'}).then(refreshNow).catch(function(){})});
  /* courbe : 20 Hz → 20 kHz (échelle log), ±15 dB */
  var NS='http'+':'+'//www.w3.org/2000/svg',W=320,H=100;
  function el(tag,at){var e=document.createElementNS(NS,tag);for(var k in at)e.setAttribute(k,at[k]);return e}
  function X(f){return W*Math.log(f/20)/Math.log(1000)}function Y(d){return H/2-Math.max(-15,Math.min(15,d))/15*(H/2)}
  var svg=el('svg',{viewBox:'0 0 '+W+' '+H,class:'teqcurve',role:'img','aria-label':'Courbe de l’égaliseur'});
  [-12,-6,6,12].forEach(function(d){svg.appendChild(el('path',{class:'g',d:'M0 '+Y(d).toFixed(1)+'H'+W}))});
  svg.appendChild(el('path',{class:'z',d:'M0 '+Y(0).toFixed(1)+'H'+W}));
  [[100,'100 Hz'],[1000,'1 kHz'],[10000,'10 kHz']].forEach(function(g){svg.appendChild(el('path',{class:'g',d:'M'+X(g[0]).toFixed(1)+' 0V'+H}));var tx=el('text',{x:(X(g[0])+3).toFixed(1),y:H-3});tx.textContent=g[1];svg.appendChild(tx)});
  [12,-12].forEach(function(d){var tx=el('text',{x:3,y:(Y(d)+(d>0?10:-3)).toFixed(1)});tx.textContent=(d>0?'+':'−')+'12 dB';svg.appendChild(tx)});
  var path=el('path',{class:'c',d:''});svg.appendChild(path);
  var dots=[0,1,2,3,4].map(function(){var c=el('circle',{r:3.5,cx:0,cy:0});svg.appendChild(c);return c});
  var lastLab='';
  t.draw=function(){
    var st=t.st,N=96,d='';
    for(var k=0;k<=N;k++){var f=20*Math.pow(1000,k/N);d+=(k?'L':'M')+X(f).toFixed(1)+' '+Y(teqResp(st.db,st.hz,f)).toFixed(1)}
    path.setAttribute('d',d);
    dots.forEach(function(c,i){c.setAttribute('cx',X(st.hz[i]).toFixed(1));c.setAttribute('cy',Y(st.db[i]).toFixed(1))});
    svg.setAttribute('class','teqcurve'+(st.on?'':' off'));
    var lab=st.on?'Courbe de l’égaliseur : '+TEQ_BANDS.map(function(b,i){return b[0]+' '+fmt(st.db[i])}).join(', ')+' dB':'Égaliseur arrêté (courbe en pointillés : ce qu’il ferait une fois en marche)';
    if(lab!==lastLab){lastLab=lab;svg.setAttribute('aria-label',lab)}};
  /* 5 curseurs verticaux */
  var bandsRow=h('div',{class:'teqbands'});
  TEQ_BANDS.forEach(function(b,i){
    var val=h('span',{class:'db',text:'0,0'}),hz=h('span',{class:'hz',text:hzTxt(b[3])}),key='teq_b'+(i+1)+'_db';
    var sl=slider({min:-TEQ_MAX,max:TEQ_MAX,step:.5,value:0,label:b[0]+' (dB)'+sfx,onLive:function(v){t.st.db[i]=v;t.st.on=true;val.textContent=fmt(v);t.draw()},onInput:function(v){var q={teq_on:1};q[key]=v;sendT(q)}});
    sl.setAttribute('aria-orientation','vertical');
    sl.addEventListener('dblclick',function(){sl.value=0;sl.fill();sl.lastUser=Date.now();t.st.db[i]=0;val.textContent=fmt(0);t.draw();var q={};q[key]=0;sendT(q)});
    bandsRow.appendChild(h('div',{class:'fcol'},[h('span',{class:'lab',text:b[0]}),h('div',{class:'vf'},[sl]),val,hz]));
    t.bands.push({sl:sl,val:val,hz:hz})});
  /* gain d’entrée */
  var pval=h('span',{class:'val',text:'0,0 dB'});
  var psl=slider({min:-12,max:6,step:.5,value:0,label:'Gain d’entrée de l’égaliseur (dB)'+sfx,onLive:function(v){t.st.pre=v;pval.textContent=numTxt(v,'dB')},onInput:function(v){sendT({teq_on:1,teq_preamp_db:v})}});
  psl.addEventListener('dblclick',function(){psl.value=0;psl.fill();psl.lastUser=Date.now();t.st.pre=0;pval.textContent=numTxt(0,'dB');sendT({teq_preamp_db:0})});
  var preRow=h('div',{class:'row'},[h('label',{text:'Gain d’entrée'}),psl,pval,h('span')]);
  /* fréquences des bandes */
  var det=h('details',null,[h('summary',{text:'Fréquences des bandes'})]);
  TEQ_BANDS.forEach(function(b,i){
    var val=h('span',{class:'val',text:hzTxt(b[3])}),key='teq_b'+(i+1)+'_hz';
    var sl=slider({min:0,max:1000,step:1,value:hzPos(i,b[3]),label:'Fréquence — '+b[0]+sfx,onLive:function(v){var f=hzOf(i,v);t.st.hz[i]=f;t.st.on=true;val.textContent=hzTxt(f);t.bands[i].hz.textContent=hzTxt(f);t.draw()},onInput:function(v){var q={teq_on:1};q[key]=hzOf(i,v);sendT(q)}});
    sl.addEventListener('dblclick',function(){sl.value=hzPos(i,b[3]);sl.lastUser=Date.now();t.st.hz[i]=b[3];val.textContent=hzTxt(b[3]);t.bands[i].hz.textContent=hzTxt(b[3]);t.draw();var q={};q[key]=b[3];sendT(q)});
    det.appendChild(h('div',{class:'row'},[h('label',{text:b[0]}),sl,val,h('span')]));t.fr.push({sl:sl,val:val})});
  /* préréglages */
  var pre=h('div',{class:'fx teqpre'});
  TEQ_PRESETS.forEach(function(d){
    var b=h('button',{class:'btn',type:'button','aria-pressed':'false','aria-label':'Préréglage égaliseur : '+d[0]+sfx,text:d[0]});
    b.addEventListener('click',function(){var q={teq_on:d[1].some(function(g){return g!==0})?1:0,teq_preamp_db:presetPre(d)};d[1].forEach(function(g,i){q['teq_b'+(i+1)+'_db']=g;q['teq_b'+(i+1)+'_hz']=TEQ_BANDS[i][3]});send('POST','/v1/sources/'+id+'/teq',q).then(refreshNow).catch(function(){})});
    pre.appendChild(b);t.pre.push({btn:b,d:d})});
  t.root=h('div',{class:'teq','data-teq':String(id)+(adv?'-adv':'')},[
    h('div',{class:'teqhead'},[h('span',{class:'hint nomargin',text:'Agit sur le casque, le vocal et le live. Double-clic : retour à zéro.'}),tog]),
    svg,bandsRow,preRow,det,h('p',{class:'fxh',text:'Préréglages'}),pre]);
  t.update=function(e){
    var st=t.st;st.on=!!e.teq_on;tog.setAttribute('aria-pressed',st.on?'true':'false');tog.classList.toggle('on',st.on);
    t.bands.forEach(function(o,i){var v=e['teq_b'+(i+1)+'_db'],f=e['teq_b'+(i+1)+'_hz'];
      o.sl.setValue(v);if(!o.sl.busy()){st.db[i]=v;o.val.textContent=fmt(v)}
      var q=t.fr[i];q.sl.setValue(hzPos(i,f));if(!q.sl.busy()){st.hz[i]=f;q.val.textContent=hzTxt(f);o.hz.textContent=hzTxt(f)}});
    psl.setValue(e.teq_preamp_db);if(!psl.busy()){st.pre=e.teq_preamp_db;pval.textContent=numTxt(e.teq_preamp_db,'dB')}
    t.pre.forEach(function(p){var flat=p.d[1].every(function(g){return g===0}),on=(st.on||flat)&&p.d[1].every(function(g,i){return near(st.db[i],g)&&near(st.hz[i],TEQ_BANDS[i][3])})&&near(st.pre,presetPre(p.d));
      p.btn.setAttribute('aria-pressed',on?'true':'false');p.btn.classList.toggle('on',on)});
    t.draw()};
  t.draw();return t}
var MUTE_ICON=['M4 9h4l5-4v14l-5-4H4z','M17 9l4 6','M21 9l-4 6'];
var SCALE=[12,0,-12,-24,-36,-48,-60];
function meterScale(vals,lo,hi,pad,len){vals=vals||SCALE;lo=lo===undefined?-60:lo;hi=hi===undefined?12:hi;pad=pad===undefined?11:pad;len=len||178;
  var sc=h('div',{class:'scale','aria-hidden':'true'});vals.forEach(function(v){var t=h('span',{text:(v>0?'+':'')+String(v).replace('-','−')});t.style.top=(pad+(1-(v-lo)/(hi-lo))*len)+'px';sc.appendChild(t)});return sc}
var DOCK_SCALE=[0,-6,-12,-18,-24,-36,-60];
function cardHead(s){var who=whoOf(s);return h('div',{class:'cardhead'},[who,kebab(s,'',who)])}
function fxGroup(k){return /^(nr_|voice_)/.test(k)?'Voix':/^reverb_/.test(k)?'Réverb':/^echo_/.test(k)?'Écho':/^gate_/.test(k)?'Anti-bruit':/^eq_/.test(k)?'Égaliseur':'Compresseur'}
/* interrupteur « M’entendre avec… » : carte (vue simple), chaîne d’effets (vue avancée) et page Voix s’en servent */
function monitorSwitch(src,key,label,desc,reg){
  var b=h('button',{class:'mswitch',type:'button','aria-pressed':'false'},[h('span',{class:'mtrack','aria-hidden':'true'},[h('i')]),h('span',{class:'mtxt'},[h('b',{text:label}),h('small',{text:desc})])]);
  b.addEventListener('click',function(){var q={};q[key]='toggle';send('POST','/v1/sources/'+src.id+'/fx',q).then(refreshNow).catch(function(){})});
  reg[key]=b;return b}
function buildCard(s){
  var c={id:s.id,fx:!!s.fx,samples:null};
  var meter=h('i'),lvl=h('span',{class:'db',text:'−∞'});
  var on=s.kind==='app'?otherNote(s):null;var root=h('div',{class:'card chan','data-source':String(s.id)},on?[cardHead(s),on.el]:[cardHead(s)]);
  c.meter=meter;c.lvl=lvl;c.root=root;c.other=on;
  var body=h('div',{class:'chbody'}),muteRow=h('div',{class:'mutes'});
  body.appendChild(h('div',{class:'fcol metcol'},[h('span',{class:'lab',text:'Entrée'}),h('div',{class:'metwrap mw2'},[h('div',{class:'vm vm2','aria-hidden':'true'},[meter]),faderScale()]),lvl]));
  function pair(kind,label,dbKey,muteKey,apiDb,apiMute,glyph){
    var val=h('span',{class:'db'}),mute=h('button',{class:'btn danger mutebtn','aria-pressed':'false','aria-label':'Couper : '+label,title:'Couper : '+label,type:'button'});
    mute.glyph=glyph;mute.ic=icon(glyph,18);mute.appendChild(mute.ic);mute.t=h('span',{text:label});mute.appendChild(mute.t);
    function push(d){var q={};q[apiDb]=d;send('POST','/v1/sources/'+s.id+'/sends',q).catch(function(){})}
    var sl=dbslider({label:label+' — '+s.name,onLive:function(d){val.textContent=fmt(d)+' dB'},onInput:push});
    sl.setAttribute('aria-orientation','vertical');
    sl.addEventListener('dblclick',function(){sl.zero();val.textContent='0,0 dB';push(0)});
    mute.addEventListener('click',function(){var q={};q[apiMute]='toggle';send('POST','/v1/sources/'+s.id+'/sends',q).then(refreshNow).catch(function(){})});
    body.appendChild(h('div',{class:'fcol'},[h('span',{class:'lab',text:label}),faderBox(sl),val]));muteRow.appendChild(mute);
    c[kind]={sl:sl,val:val,mute:mute,dbKey:dbKey,muteKey:muteKey};
  }
  pair('head','Casque','head_db','head_mute','head_db','head_mute',GLYPH.headset);
  pair('stream','Vocal','stream_db','stream_mute','stream_db','stream_mute',STREAM_ICON);
  root.appendChild(body);root.appendChild(muteRow);c.route=routeRow(s,'');root.appendChild(c.route);
  var more=null;
  if(s.teq){c.teq=buildTeq(s,false);root.appendChild(h('details',{class:'teqbox','data-keep':'teq'+s.id},[h('summary',{text:'Égaliseur'}),c.teq.root]))}
  if(s.fx){
    c.tog={};c.pre=[];
    var VT_ICO={nr_on:ICO_NR,gate_on:ICO_GATE,eq_on:MIX_ICON,comp_on:ICO_COMP,reverb_on:ICO_REV,echo_on:ICO_ECHO};
    function fxSend(q){send('POST','/v1/sources/'+s.id+'/fx',q).then(refreshNow).catch(function(){})}
    function tiles(list){var w=h('div',{class:'vtiles'});
      list.forEach(function(t){var b=h('button',{class:'btn vtile',type:'button','aria-pressed':'false',title:t[2]||''},[icon(VT_ICO[t[0]],22),h('span',{text:t[1]})]);
        b.addEventListener('click',function(){var q={};q[t[0]]='toggle';fxSend(q)});w.appendChild(b);c.tog[t[0]]=b});return w}
    function presets(host,label,hint,defs,cls,toQuery,isOn){host.appendChild(h('p',{class:'fxh'},[document.createTextNode(label),hint?h('small',{text:' · '+hint}):document.createTextNode('')]));var w=h('div',{class:cls});
      defs.forEach(function(d){var b=h('button',{class:'btn',type:'button','aria-pressed':'false',text:d[0]});
        b.addEventListener('click',function(){fxSend(toQuery(d))});w.appendChild(b);c.pre.push({btn:b,d:d,isOn:isOn})});host.appendChild(w)}
    /* les quatre réglages de base, toujours sous les yeux */
    root.appendChild(h('p',{class:'fxh',text:'Ma voix'}));root.appendChild(tiles(VOICE_TOGGLES));
    more=h('details',{class:'fxmore','data-keep':'fx'+s.id},[h('summary',{text:'Effets et réglages du micro'})]);
    /* trois onglets : voix, ambiance, réglages fins */
    var tabs=h('div',{class:'fxtabs',role:'tablist','aria-label':'Effets du micro'}),panels={};
    var FXTABS=[['voix','Voix'],['amb','Ambiance'],['fin','Réglages fins']];
    function pickTab(k,focus){FXTABS.forEach(function(t){var on=t[0]===k,bt=tabs.querySelector('[data-t="'+t[0]+'"]');bt.setAttribute('aria-selected',on?'true':'false');bt.tabIndex=on?0:-1;panels[t[0]].hidden=!on;if(on&&focus)bt.focus()});try{localStorage.setItem('soriq-fxtab',k)}catch(e){}}
    FXTABS.forEach(function(t,i){var bt=h('button',{type:'button',role:'tab','data-t':t[0],id:'fxt-'+s.id+'-'+t[0],'aria-controls':'fxp-'+s.id+'-'+t[0],'aria-selected':'false',tabindex:'-1',text:t[1]});
      bt.addEventListener('click',function(){pickTab(t[0])});
      bt.addEventListener('keydown',function(e){var d=e.key==='ArrowRight'?1:e.key==='ArrowLeft'?-1:0;if(!d)return;e.preventDefault();pickTab(FXTABS[(i+d+FXTABS.length)%FXTABS.length][0],true)});tabs.appendChild(bt);
      panels[t[0]]=h('div',{class:'fxpanel',role:'tabpanel',id:'fxp-'+s.id+'-'+t[0],'aria-labelledby':'fxt-'+s.id+'-'+t[0]});panels[t[0]].hidden=true});
    more.appendChild(tabs);FXTABS.forEach(function(t){more.appendChild(panels[t[0]])});
    /* onglet Voix */
    var pv=panels.voix;
    presets(pv,'Changer de voix','vocal et live seulement, +50 ms quand c’est activé',VOICE_PRESETS,'pgrid',
      function(d){return {voice_on:d[1],voice_pitch_st:d[2],voice_formant_st:d[3]}},
      function(d,f){return d[1]?(f.voice_on&&near(f.voice_pitch_st,d[2])&&near(f.voice_formant_st,d[3])):!f.voice_on});
    pv.appendChild(monitorSwitch(s,'fx_voice_monitor_on','Retour voix','Dans ton casque aussi, à la place de ta voix directe : ton casque a +50 ms de retard tant que c’est allumé.',c.tog));
    var cal=h('div',{class:'calib'});cal.hidden=true;c.cal=cal;
    var calBtn=h('button',{class:'btn calbtn',type:'button',text:'Régler l’anti-bruit pour mon micro'});calBtn.addEventListener('click',function(){startCalib(c)});c.calBtn=calBtn;
    pv.appendChild(calBtn);pv.appendChild(cal);
    /* onglet Ambiance */
    var pa=panels.amb;
    pa.appendChild(h('p',{class:'fxh'},[document.createTextNode('Ambiance'),h('small',{text:' · chaque effet allumé s’entend dans le vocal et le live'})]));
    pa.appendChild(tiles([['reverb_on','Réverb','écho de salle : s’entend dans le vocal et le live'],['echo_on','Écho','répétitions : s’entend dans le vocal et le live']]));
    presets(pa,'Type de salle','allume la réverb',ROOMS,'pills',
      function(d){return {reverb_on:1,reverb_size_pct:d[1],reverb_damp_pct:d[2],reverb_predelay_ms:d[3],reverb_mix_pct:d[4]}},
      function(d,f){return f.reverb_on&&near(f.reverb_size_pct,d[1])&&near(f.reverb_damp_pct,d[2])&&near(f.reverb_predelay_ms,d[3])&&near(f.reverb_mix_pct,d[4])});
    presets(pa,'Type d’écho','allume l’écho',ECHOES,'pills',
      function(d){return {echo_on:1,echo_time_ms:d[1],echo_feedback_pct:d[2],echo_mix_pct:d[3],echo_damp_pct:d[4]}},
      function(d,f){return f.echo_on&&near(f.echo_time_ms,d[1])&&near(f.echo_feedback_pct,d[2])&&near(f.echo_mix_pct,d[3])&&near(f.echo_damp_pct,d[4])});
    pa.appendChild(monitorSwitch(s,'fx_monitor_on','Retour écho et réverb','Dans ton casque aussi (ta voix directe y reste instantanée).',c.tog));
    /* onglet Réglages fins : des curseurs rangés par effet */
    var pf=panels.fin;c.fxs={};var gbar=h('div',{class:'pills fxgroups',role:'group','aria-label':'Choisir un effet à régler'}),gpan={},gorder=[];
    pf.appendChild(gbar);
    FX_SLIDERS.forEach(function(f){var g=fxGroup(f[0]);
      if(!gpan[g]){gorder.push(g);gpan[g]=h('div',{class:'fxgrp','data-g':g});gpan[g].hidden=true;pf.appendChild(gpan[g])}
      var val=h('span',{class:'val'});var sl=slider({min:f[2],max:f[3],step:f[4],value:0,label:f[1],onLive:function(v){val.textContent=String(v).replace('.',',').replace('-','−')},onInput:function(v){var q={};q[f[0]]=v;send('POST','/v1/sources/'+s.id+'/fx',q).catch(function(){})}});
      gpan[g].appendChild(h('div',{class:'frow'},[h('div',{class:'frhead'},[h('label',{text:f[1]}),val]),sl]));c.fxs[f[0]]={sl:sl,val:val}});
    function pickGroup(g){gorder.forEach(function(x){gpan[x].hidden=x!==g;gbar.querySelector('[data-g="'+x+'"]').setAttribute('aria-pressed',x===g?'true':'false')});try{localStorage.setItem('soriq-fxgrp',g)}catch(e){}}
    gorder.forEach(function(g){var bt=h('button',{class:'btn',type:'button','data-g':g,'aria-pressed':'false',text:g});bt.addEventListener('click',function(){pickGroup(g)});gbar.appendChild(bt)});
    var wg=gorder[0];try{wg=localStorage.getItem('soriq-fxgrp')||wg}catch(e){}if(!gpan[wg])wg=gorder[0];pickGroup(wg);
    var wanted='voix';try{wanted=localStorage.getItem('soriq-fxtab')||'voix'}catch(e){}if(!panels[wanted])wanted='voix';pickTab(wanted);
    root.appendChild(more);
  }
  /* un tiroir ouvert ou fermé le reste (au prochain lancement aussi) */
  Array.prototype.forEach.call(root.querySelectorAll('details[data-keep]'),function(d){var k='soriq-open-'+d.getAttribute('data-keep').replace(/\d+$/,'');var v=null;try{v=localStorage.getItem(k)}catch(e){}if(v==='1')d.open=true;d.addEventListener('toggle',function(){try{localStorage.setItem(k,d.open?'1':'0')}catch(e){}})});
  c.root=root;return c}
function updateCard(c,s){
  paintRoute(c.route,s);c.root.classList.toggle('off',!!s.offline);c.root.classList.toggle('unplug',!!s.lost);if(c.other)c.other.update(s);
  setVM2(c.meter,srcDb(s));c.lvl.textContent=srcDb(s)<=-90?'−∞':srcDb(s).toFixed(0).replace('-','−');
  [['head','head_db','head_mute'],['stream','stream_db','stream_mute']].forEach(function(p){var o=c[p[0]];o.sl.setDb(s[p[1]]);if(!o.sl.busy()){o.val.textContent=fmt(s[p[1]])+' dB'}o.mute.setAttribute('aria-pressed',s[p[2]]?'true':'false');var cut=!!s[p[2]];if(o.mute.cut!==cut){o.mute.cut=cut;var ni=icon(cut?MUTE_ICON:o.mute.glyph,18);o.mute.replaceChild(ni,o.mute.ic);o.mute.ic=ni}});
  if(c.teq&&s.teq)c.teq.update(s.teq);
  if(c.fx&&s.fx){for(var k in c.tog)c.tog[k].setAttribute('aria-pressed',s.fx[k]?'true':'false'),c.tog[k].classList.toggle('on',!!s.fx[k]);
    c.pre.forEach(function(p){var on=!!p.isOn(p.d,s.fx);p.btn.setAttribute('aria-pressed',on?'true':'false');p.btn.classList.toggle('on',on)});
    for(var f in c.fxs){var o=c.fxs[f];o.sl.setValue(s.fx[f]);if(!o.sl.busy())o.val.textContent=String(s.fx[f]).replace('-','−')}}
  if(c.samples)c.samples.push(srcDb(s))}
/* ---- tuile « + » du Mixeur : ajouter une application ou un périphérique sans passer par la page Sources ---- */
var addTileEl=null,pick=null;
function addTile(){
  if(addTileEl)return addTileEl;
  addTileEl=h('button',{class:'addtile',type:'button'},[icon(['M12 5v14','M5 12h14'],64),h('b',{text:'Ajouter une source'}),h('small',{text:'Application, jeu ou périphérique audio'})]);
  addTileEl.addEventListener('click',openPick);return addTileEl}
function closePick(){
  if(!pick)return;clearInterval(pick.timer);document.removeEventListener('keydown',pick.keys,true);pick.root.remove();pick=null;
  if(addTileEl&&document.body.contains(addTileEl))addTileEl.focus()}
function openPick(){
  if(pick)return;
  var mode='app',seq=0,lastKey='',list=h('div',{class:'addlist',role:'list','aria-live':'polite'}),help=h('p',{class:'hint'});
  var bApp=h('button',{class:'btn',type:'button','aria-pressed':'true',text:'Application ou jeu'}),bDev=h('button',{class:'btn',type:'button','aria-pressed':'false',text:'Périphérique audio'});
  var close=h('button',{class:'btn',type:'button',text:'Fermer'});
  var panel=h('div',{class:'pickpanel',role:'dialog','aria-modal':'true','aria-labelledby':'pick-title'},[h('h2',{id:'pick-title',text:'Ajouter une source'}),h('div',{class:'pills pickmode',role:'group','aria-label':'Type de source'},[bApp,bDev]),help,list,h('div',{class:'pickfoot'},[close])]);
  var root=h('div',{class:'pickwrap'},[panel]);document.body.appendChild(root);
  var HELP={app:'Les applications qui jouent du son apparaissent ici. Lance Spotify, Discord ou ton jeu.',dev:'Un micro, un câble virtuel, une carte son : Soriq le lit et le mixe comme les autres sources.'};
  function load(silent){
    var mine=++seq,app=mode==='app';help.textContent=HELP[mode];
    api('GET',app?'/v1/apps':'/v1/devices').then(function(r){
      if(mine!==seq||!pick)return;
      var items=app?r.apps:r.devices,key=mode+JSON.stringify(items.map(function(c){return[c.key,c.name,c.added,c.active]}));
      if(key===lastKey&&list.childNodes.length)return;lastKey=key;
      var fk=document.activeElement&&document.activeElement.dataset?document.activeElement.dataset.ckey:'';
      list.textContent='';
      if(!items.length){list.appendChild(h('div',{class:'empty',text:app?'Aucune application ne joue de son pour l’instant.':'Aucun périphérique audio trouvé.'}));return}
      items.forEach(function(c){
        var b=h('button',{class:'btn',type:'button','aria-label':(c.added?'Déjà ajoutée : ':'Ajouter ')+c.name,text:c.added?'Déjà ajoutée':'Ajouter'});b.dataset.ckey=c.key;
        if(c.added)b.disabled=true;
        b.addEventListener('click',function(){b.disabled=true;send('POST','/v1/sources/add',{kind:app?'app':'device',key:c.key,name:c.name}).then(function(){refreshNow();loadCandidates(true);closePick()}).catch(function(){b.disabled=false})});
        var sub=app?(c.active?'joue du son':'silencieuse'):(c.active?'disponible':'inactif');
        list.appendChild(h('div',{class:'addrow',role:'listitem'},[h('div',{class:'who'},[app?avatar(c.name,c.icon||''):glyphBox(c.name,'device'),h('div',null,[h('b',{text:c.name}),h('small',{class:c.active?'live':'idle',text:sub})])]),h('div',{class:'addact'},[b])]))});
      if(fk){var again=list.querySelector('[data-ckey="'+fk.replace(/"/g,'')+'"]');if(again&&!again.disabled)again.focus()}
    }).catch(function(e){if(silent===true||mine!==seq||String(e.message)==='401')return;list.textContent='';lastKey='';list.appendChild(h('div',{class:'empty',text:'Liste indisponible pour l’instant : '+e.message}))})}
  function setMode(m){mode=m;lastKey='';bApp.setAttribute('aria-pressed',m==='app'?'true':'false');bDev.setAttribute('aria-pressed',m==='dev'?'true':'false');load()}
  bApp.addEventListener('click',function(){setMode('app')});bDev.addEventListener('click',function(){setMode('dev')});close.addEventListener('click',closePick);
  root.addEventListener('mousedown',function(e){if(e.target===root)closePick()});
  var keys=function(e){
    if(e.key==='Escape'){e.preventDefault();e.stopPropagation();closePick();return}
    if(e.key!=='Tab')return;
    var f=[].slice.call(panel.querySelectorAll('button:not([disabled])'));if(!f.length)return;
    var first=f[0],last=f[f.length-1];
    if(!panel.contains(document.activeElement)){e.preventDefault();first.focus()}
    else if(e.shiftKey&&document.activeElement===first){e.preventDefault();last.focus()}
    else if(!e.shiftKey&&document.activeElement===last){e.preventDefault();first.focus()}};
  document.addEventListener('keydown',keys,true);
  pick={root:root,keys:keys,timer:setInterval(function(){if(!document.hidden)load(true)},2000)};
  load();bApp.focus()}

/* pistes de la veille : ce sont de vraies cartes (voir « offline » dans l'état) même si le programme est fermé ; elles se rebranchent toutes seules */
function renderSources(list){
  var key=list.map(function(s){return s.id+':'+s.name+':'+(s.fx?1:0)+(s.teq?1:0)+(s.has_icon?1:0)}).join('|');
  if(key!==srcKey){srcKey=key;var box=$('sources');box.textContent='';cards=list.map(buildCard);cards.forEach(function(c){box.appendChild(c.root)});restoreFocus();
    if(!list.length)box.appendChild(h('div',{class:'empty',text:'Aucune source : le moteur n’a trouvé aucun micro.'}));
    box.appendChild(addTile())}
  list.forEach(function(s,i){updateCard(cards[i],s)})}

/* ---- page Sources : liste des sources actives ---- */
var actKey='',actRows=[];
function renderActive(list){
  var box=$('active-list'),key=list.map(function(s){return s.id+':'+s.name+':'+(s.removable?1:0)}).join('|');
  if(key!==actKey){actKey=key;box.textContent='';
    actRows=list.map(function(s){
      var fill=h('i'),val=h('span',{class:'db',text:'−∞ dB'});
      var act=h('div',{class:'addact'});if(s.removable)act.appendChild(rmBtn(s,'Retirer '+s.name));
      box.appendChild(h('div',{class:'addrow arow',role:'listitem'},[h('div',{class:'who'},[sourceIcon(s),h('div',{class:'arow-main'},[h('b',{text:s.name}),h('div',{class:'arow-meter'},[h('div',{class:'hm','aria-hidden':'true'},[fill]),val])])]),act]));
      return {fill:fill,val:val}});
    if(!list.length)box.appendChild(h('div',{class:'empty',text:'Aucune source pour l’instant.'}))}
  list.forEach(function(s,i){var o=actRows[i];if(!o)return;var d=srcDb(s);o.fill.style.width=(100-Math.max(0,Math.min(100,(d+60)/60*100))).toFixed(1)+'%';o.val.textContent=d<=-90?'−∞ dB':String(Math.round(d)).replace('-','−')+' dB'})}

/* ---- calibration du gate ---- */
function quant(a,q){var b=a.slice().sort(function(x,y){return x-y});return b[Math.min(b.length-1,Math.floor(q*b.length))]}
function startCalib(c){
  if(c.running)return;c.running=true;c.calBtn.disabled=true;c.cal.hidden=false;c.cal.textContent='';
  var msg=h('p',{class:'big'}),sub=h('p'),bar=h('div',{class:'bar'},[h('i')]);c.cal.appendChild(msg);c.cal.appendChild(sub);c.cal.appendChild(bar);
  function phase(text,subtext,ms,done){msg.textContent=text;sub.textContent=subtext;c.samples=[];var t0=Date.now();
    var iv=setInterval(function(){var f=Math.min(1,(Date.now()-t0)/ms);bar.firstChild.style.width=(f*100)+'%';if(f>=1){clearInterval(iv);var s=c.samples;c.samples=null;done(s)}},50)}
  function end(){c.running=false;c.calBtn.disabled=false}
  phase('1/2 · Ne dis rien…','Reste silencieux 3 secondes : je mesure le bruit de ta pièce.',3000,function(silence){
    phase('2/2 · Parle comme au stream','Dis une phrase normale, pendant 4 secondes.',4000,function(speech){
      var noise=quant(silence,.95),voice=quant(speech,.9);bar.hidden=true;
      if(silence.length<5||speech.length<5){msg.textContent='Mesure impossible';sub.textContent='Le moteur ne répond pas assez vite. Réessaie.';end();return}
      if(voice-noise<10){msg.textContent='Pas assez de différence';sub.textContent='Silence : '+noise.toFixed(0).replace('-','−')+' dBFS, voix : '+voice.toFixed(0).replace('-','−')+' dBFS. Parle plus fort ou rapproche-toi du micro, puis recommence.';end();return}
      var thr=Math.max(-80,Math.min(-20,Math.round(noise+(voice-noise)*.5)));
      send('POST','/v1/sources/'+c.id+'/fx',{gate_threshold_db:thr,gate_on:1}).then(function(){
        msg.textContent='Anti-bruit réglé à '+String(thr).replace('-','−')+' dBFS';sub.textContent='Silence mesuré : '+noise.toFixed(0).replace('-','−')+' dBFS · ta voix : '+voice.toFixed(0).replace('-','−')+' dBFS. Il est activé.';refreshNow()}).catch(function(){msg.textContent='Réglage refusé';sub.textContent='Le moteur n’a pas accepté la valeur.'}).then(end)})})}

/* ---- pads ---- */
var padKey='',padEls={},padCan=false,padMax=64,padCount=0;
var PAD_HUE=6;
function padHue(name){var n=0,t=String(name);for(var i=0;i<t.length;i++)n=(n*31+t.charCodeAt(i))>>>0;return n%PAD_HUE}
function padStatus(msg,bad){var e=$('pad-status');if(!msg){e.hidden=true;e.textContent='';return}e.hidden=false;e.textContent=msg;e.className='padstatus'+(bad?' bad':'')}
/* un son choisi par l'utilisateur → WAV mono 16 bits (la page sait lire MP3, OGG, M4A, FLAC…, le moteur ne lit que du WAV) */
function padEncodeWav(buf){
  var n=buf.length,ch=buf.numberOfChannels,sr=buf.sampleRate,out=new Int16Array(n),tmp=[],c,i;
  for(c=0;c<ch;c++)tmp.push(buf.getChannelData(c));
  for(i=0;i<n;i++){var v=0;for(c=0;c<ch;c++)v+=tmp[c][i];v/=ch;v=Math.max(-1,Math.min(1,v));out[i]=v<0?Math.round(v*32768):Math.round(v*32767)}
  var bytes=out.length*2,ab=new ArrayBuffer(44+bytes),dv=new DataView(ab);
  function str(o,t){for(var k=0;k<t.length;k++)dv.setUint8(o+k,t.charCodeAt(k))}
  str(0,'RIFF');dv.setUint32(4,36+bytes,true);str(8,'WAVE');str(12,'fmt ');dv.setUint32(16,16,true);dv.setUint16(20,1,true);dv.setUint16(22,1,true);dv.setUint32(24,sr,true);dv.setUint32(28,sr*2,true);dv.setUint16(32,2,true);dv.setUint16(34,16,true);str(36,'data');dv.setUint32(40,bytes,true);
  new Int16Array(ab,44).set(out);return ab}
function padDecode(file){
  return file.arrayBuffer().then(function(ab){
    var Ctx=window.AudioContext||window.webkitAudioContext;if(!Ctx)throw new Error('ce navigateur ne sait pas lire les fichiers audio');
    var ctx;try{ctx=new Ctx({sampleRate:48000})}catch(e){ctx=new Ctx()}
    return ctx.decodeAudioData(ab).catch(function(){throw new Error('format non reconnu')}).then(function(b){try{ctx.close()}catch(e){}return b},function(e){try{ctx.close()}catch(x){}throw e})})}
var PAD_MAX_SEC=300;
function padAddFiles(files){
  var list=Array.prototype.slice.call(files||[]);if(!list.length)return;
  var done=0,okN=0,fails=[];
  function next(){
    if(!list.length){padStatus(okN?(okN===1?'1 son ajouté.':okN+' sons ajoutés.')+(fails.length?' Refusés : '+fails.join(' · '):''):'Aucun son ajouté. '+fails.join(' · '),!okN);refreshPads(true);return}
    var f=list.shift();done++;var label=f.name;
    if(padCount+okN>=padMax){fails.push(label+' (déjà '+padMax+' sons : retires-en un)');list.length=0;return next()}
    padStatus('Ajout de « '+label+' »…'+(done>1||list.length?' ('+done+'/'+(done+list.length)+')':''),false);
    padDecode(f).then(function(b){
      if(b.duration>PAD_MAX_SEC)throw new Error('trop long : '+Math.ceil(b.duration/60)+' min, 5 min au plus');
      if(b.duration<0.02)throw new Error('son vide');
      var nm=f.name.replace(/\.[^.]+$/,'')||'Son';
      return api('POST','/v1/pads/upload',{name:nm},new Blob([padEncodeWav(b)],{type:'application/octet-stream'}))}).then(function(){okN++},function(e){fails.push(label+' ('+(String(e.message||e)==='400'?'refusé':e.message||e)+')')}).then(next)}
  next()}
function padSetup(){
  var add=$('pad-add'),fi=$('pad-file');
  add.addEventListener('click',function(){fi.click()});
  fi.addEventListener('change',function(){var fl=fi.files;padAddFiles(fl);fi.value=''});
  var sec=$('sec-pads');
  ['dragenter','dragover'].forEach(function(t){sec.addEventListener(t,function(e){if(!padCan)return;e.preventDefault();sec.classList.add('drop')})});
  ['dragleave','drop'].forEach(function(t){sec.addEventListener(t,function(e){if(t==='dragleave'&&sec.contains(e.relatedTarget))return;sec.classList.remove('drop')})});
  sec.addEventListener('drop',function(e){if(!padCan)return;e.preventDefault();padAddFiles(e.dataTransfer&&e.dataTransfer.files)});
  $('pad-stop').addEventListener('click',function(){send('POST','/v1/pads/stop_all').then(function(){padsPlaying={};refreshPads(true)}).catch(function(){})})}
function dbTxt(v){var r=Math.round(v);return (r>0?'+':r<0?'−':'')+Math.abs(r)+' dB'}
function padBuild(grid,p){
  var hue=padHue(p.name);
  var nameEl=h('b',{text:p.name}),sp=h('span',{class:'dur'}),bar=h('i'),track=h('span',{class:'pbar','aria-hidden':'true'},[bar]);
  var ini=h('i',{class:'ini','aria-hidden':'true',text:(Array.from(String(p.name).trim())[0]||'?').toUpperCase()});
  var go=h('button',{class:'go',type:'button','aria-label':'Jouer '+p.name},[ini,h('div',{class:'nm'},[nameEl,sp])]);
  function sw(ic,txt,lab){var b=h('button',{class:'btn sw',type:'button','aria-pressed':'true','aria-label':lab});b.appendChild(icon(ic,16));b.appendChild(h('span',{text:txt}));return b}
  var hd=sw(GLYPH.headset,'Casque','Casque : '+p.name),st=sw(STREAM_ICON,'Vocal','Vocal : '+p.name),lv=null;
  var dest=h('div',{class:'dest'},[hd,st]);
  if(OBS_ON){lv=sw(GLYPH.monitor,'Live','Live : '+p.name);dest.appendChild(lv)}
  var vol=slider({min:-30,max:6,step:1,value:p.gain_db,label:'Volume de '+p.name,snap:1,snapTo:0,onInput:function(v){send('POST','/v1/pads/'+p.id+'/settings',{gain_db:v}).catch(function(){})},onLive:function(v){vt.textContent=dbTxt(v)}});
  var vt=h('span',{class:'vt',text:dbTxt(p.gain_db)});
  var loop=h('button',{class:'btn loopbtn',type:'button','aria-pressed':'false',text:'Boucle','aria-label':'Boucle : '+p.name});
  var volrow=h('div',{class:'padvol'},[h('span',{class:'vl',text:'Volume'}),vol,vt]);
  var ren=h('button',{class:'btn sm',type:'button',text:'Renommer','aria-label':'Renommer '+p.name}),del=h('button',{class:'btn sm danger',type:'button',text:'Retirer','aria-label':'Retirer '+p.name});
  var sub=h('span',{class:'pfsub'},[ren,del]),foot=h('div',{class:'padfoot'},[sub,loop]);
  var el=h('div',{class:'pad c'+hue,'data-pad':String(p.id)},[go,track,dest,volrow,foot]);
  go.addEventListener('click',function(){padsPlaying[p.id]=Date.now()+300;el.classList.add('playing');send('POST','/v1/pads/'+p.id+'/play',{mode:'restart'}).then(function(){refreshPads(true)}).catch(function(){el.classList.remove('playing');delete padsPlaying[p.id]})});
  function tog(b,k){b.addEventListener('click',function(){send('POST','/v1/pads/'+p.id+'/settings',(function(){var o={};o[k]='toggle';return o})()).then(function(){refreshPads(true)}).catch(function(){})})}
  tog(hd,'to_head');tog(st,'to_stream');if(lv)tog(lv,'to_obs');tog(loop,'loop');
  del.addEventListener('click',function(){
    sub.textContent='';foot.classList.add('editing');var q=h('span',{class:'ask',role:'alert',text:'Retirer « '+p.name+' » ? Le fichier du son sera supprimé.'});
    var yes=h('button',{class:'btn sm danger',type:'button',text:'Oui, retirer'}),no=h('button',{class:'btn sm',type:'button',text:'Non'});
    yes.addEventListener('click',function(){send('POST','/v1/pads/'+p.id+'/remove').then(function(){padStatus('« '+p.name+' » retiré.',false);refreshPads(true)}).catch(function(){})});
    no.addEventListener('click',function(){sub.textContent='';foot.classList.remove('editing');sub.appendChild(ren);sub.appendChild(del);del.focus()});
    sub.appendChild(q);sub.appendChild(yes);sub.appendChild(no);no.focus()});
  ren.addEventListener('click',function(){
    sub.textContent='';foot.classList.add('editing');var inp=h('input',{type:'text',class:'renin',maxlength:'60','aria-label':'Nouveau nom du son'});inp.value=p.name;
    var ok=h('button',{class:'btn sm',type:'button',text:'OK'}),no=h('button',{class:'btn sm',type:'button',text:'Annuler'});
    function cancel(){sub.textContent='';foot.classList.remove('editing');sub.appendChild(ren);sub.appendChild(del);ren.focus()}
    function go2(){var v=inp.value.trim();if(!v||v===p.name){cancel();return}send('POST','/v1/pads/'+p.id+'/rename',{name:v}).then(function(){refreshPads(true)}).catch(function(){})}
    ok.addEventListener('click',go2);no.addEventListener('click',cancel);
    inp.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();go2()}else if(e.key==='Escape'){e.preventDefault();cancel()}});
    sub.appendChild(inp);sub.appendChild(ok);sub.appendChild(no);inp.focus();inp.select()});
  grid.appendChild(el);
  padEls[p.id]={el:el,sp:sp,hd:hd,st:st,lv:lv,loop:loop,bar:bar,vol:vol,vt:vt}}
function renderPads(r){
  var list=r.pads||[],box=$('pads');
  padCan=!!r.can_add;padMax=r.max||64;padCount=list.length;
  $('pad-add').hidden=!padCan;$('pad-stop').hidden=!list.length;
  $('pad-hint').textContent=padCan?(list.length?'Clique un pad pour le jouer. Casque, Vocal et Live choisissent où il sort. Tu peux aussi glisser des fichiers audio ici.':'Glisse des fichiers audio ici ou clique « Ajouter des sons » (WAV, MP3, OGG, M4A, FLAC ; 5 minutes au plus par son).'):'Clique un pad pour le jouer. Casque, Vocal et Live choisissent où il sort.';
  var key=list.map(function(p){return p.id+':'+p.name}).join('|')+'#'+(OBS_ON?1:0)+(padCan?1:0);
  if(key!==padKey){padKey=key;box.textContent='';padEls={};
    if(!list.length){box.appendChild(h('div',{class:'empty padempty',text:padCan?'Aucun son pour l’instant. Ajoute le premier avec le bouton rose.':'Aucun son. Mets des fichiers .wav dans le dossier de sons de Soriq (ou passe --pads DOSSIER au moteur).'}));return}
    var grid=h('div',{class:'pads'});box.appendChild(grid);
    list.forEach(function(p){padBuild(grid,p)})}
  list.forEach(function(p){var o=padEls[p.id];if(!o)return;
    var optimistic=padsPlaying[p.id]&&padsPlaying[p.id]>Date.now();
    o.el.classList.toggle('playing',!!(p.playing||optimistic));
    o.sp.textContent=p.seconds.toFixed(1).replace('.',',')+' s'+(p.playing?' · en lecture':'');
    o.bar.style.width=(p.playing?Math.round((p.progress||0)*1000)/10:0)+'%';
    function pr(b,v){if(!b)return;b.setAttribute('aria-pressed',v?'true':'false');b.classList.toggle('on',!!v)}
    pr(o.hd,p.to_head);pr(o.st,p.to_stream);pr(o.lv,p.to_obs);pr(o.loop,p.loop);
    o.el.classList.toggle('routed',!!(p.to_head||p.to_stream||p.to_obs));
    o.vol.setValue(p.gain_db);if(!o.vol.busy())o.vt.textContent=dbTxt(p.gain_db)});
  for(var k in padsPlaying)if(padsPlaying[k]<=Date.now())delete padsPlaying[k];
  anyPlaying=list.some(function(p){return p.playing})}
var padsPlaying={},anyPlaying=false;

/* ---- santé audio : combien de temps prend chaque cycle, où ça coince ---- */
var HSTAGE=[['pull','lecture des sources'],['teq','égaliseur de piste'],['noise','anti-bruit'],['voice','voix changée'],['chain','gate / égaliseur / compresseur'],['vst','plugins VST3'],['ambience','écho + réverb'],['gain','gain'],['pads','pads'],['limiter','limiteur'],['out','envoi à la carte son']];
function hstageName(id){for(var i=0;i<HSTAGE.length;i++)if(HSTAGE[i][0]===id)return HSTAGE[i][1];return id}
function msTxt(v){return v.toFixed(2).replace('.',',')+' ms'}
var hl=null;
function buildHealth(box){
  hl={};var card=h('div',{class:'card health',id:'audiohealth'});
  hl.verdict=h('p',{class:'verdict wait',role:'status'});
  hl.gauge=buildGauge();
  hl.head=h('p',{class:'hl'});hl.stream=h('p',{class:'hl'});
  var tb=h('tbody'),th=h('thead',{},[h('tr',{},[h('th',{scope:'col',text:'Étape (le plus long, 10 dernières secondes)'}),h('th',{scope:'col',class:'n',text:'Casque'}),h('th',{scope:'col',class:'n',text:'Vocal'})])]);
  hl.rows={};HSTAGE.forEach(function(s){var a=h('td',{class:'n'}),b=h('td',{class:'n'}),r=h('tr',{},[h('th',{scope:'row',text:s[1]}),a,b]);tb.appendChild(r);hl.rows[s[0]]={tr:r,head:a,stream:b}});
  var det=h('details',{open:'open'},[h('summary',{text:'Détail par étape'}),h('table',{class:'stages'},[th,tb])]);
  hl.dbody=h('tbody');hl.dkey='';
  var det2=h('details',{},[h('summary',{text:'Rattrapages par source (depuis le lancement)'}),h('p',{class:'hint',text:'Rattrapage : du son en retard (≈ 27 ms) jeté d’un coup, ça s’entend comme un craquement. Manque : le lecteur n’avait plus rien à lire.'}),h('table',{},[h('thead',{},[h('tr',{},[h('th',{scope:'col',text:'Source'}),h('th',{scope:'col',class:'n',text:'Casque'}),h('th',{scope:'col',class:'n',text:'Vocal'})])]),hl.dbody])]);
  var cp=h('button',{class:'btn pinkout',type:'button',text:'Copier le rapport'}),rz=h('button',{class:'btn',type:'button',text:'Remettre à zéro'});
  hl.area=h('textarea',{readonly:'readonly','aria-label':'Rapport à copier',hidden:'hidden'});
  cp.addEventListener('click',function(){var t=healthReport(hl.last);try{navigator.clipboard.writeText(t).then(function(){toast('Rapport copié : colle-le dans la conversation')},function(){showReport(t)})}catch(e){showReport(t)}});
  rz.addEventListener('click',function(){send('POST','/v1/audio_health/reset').then(function(){toast('Compteurs remis à zéro');refreshNow()}).catch(function(){})});
  var left=h('div',{class:'hleft'}),right=h('div',{class:'hright panel'},[hl.gauge.root]);
  left.appendChild(hl.verdict);left.appendChild(hl.head);left.appendChild(hl.stream);left.appendChild(det);left.appendChild(det2);left.appendChild(h('div',{class:'tools'},[cp,rz]));left.appendChild(hl.area);
  card.appendChild(left);card.appendChild(right);
  box.appendChild(card)}
function buildGauge(){
  var g={},svg=document.createElementNS(NSV,'svg');
  ['viewBox:0 0 200 118','width:100%','focusable:false','aria-hidden:true'].forEach(function(kv){var i=kv.indexOf(':');svg.setAttribute(kv.slice(0,i),kv.slice(i+1))});
  var tr=document.createElementNS(NSV,'path'),fl=document.createElementNS(NSV,'path');
  tr.setAttribute('d','M20 104A80 80 0 0 1 180 104');tr.setAttribute('class','gtrack');fl.setAttribute('d','M20 104A80 80 0 0 1 180 104');fl.setAttribute('class','gfill');fl.setAttribute('stroke-dasharray','0 400');
  svg.appendChild(tr);svg.appendChild(fl);g.fill=fl;
  g.val=h('b',{class:'gval',text:'—'});g.cap=h('span',{class:'gcap',text:'tampon du casque'});g.pill=h('span',{class:'gpill wait',text:'mesure en cours'});g.sub=h('p',{class:'hint gsub'});
  g.root=h('div',{class:'gauge'},[h('h3',{class:'sub2',text:'Mon casque'}),h('div',{class:'garc'},[svg,h('div',{class:'gtxt'},[g.val,g.cap])]),h('div',{class:'gpillrow'},[g.pill]),g.sub,h('p',{class:'hint',text:'Le retard micro → casque n’est pas mesuré. Ici : la marge du moteur sur le tampon du casque.'})]);
  return g}
function setGauge(b,cyc){
  var g=hl.gauge,ratio=b.period_ms>0?b.compute_recent_ms/b.period_ms:0,r=Math.max(0,Math.min(1,ratio));
  g.val.textContent=b.period_ms.toFixed(1).replace('.',',')+' ms';
  g.fill.setAttribute('stroke-dasharray',(251.3*r).toFixed(1)+' 400');
  var k=cyc<200?'wait':ratio<0.5?'ok':ratio<0.8?'warn':'bad',t=cyc<200?'mesure en cours':ratio<0.5?'bon':ratio<0.8?'moyen':'élevé';
  g.pill.className='gpill '+k;g.pill.textContent=t;g.fill.setAttribute('class','gfill '+k);
  g.sub.textContent='Cycle le plus long : '+msTxt(b.compute_recent_ms)+' sur '+msTxt(b.period_ms)+' de tampon'+(b.lead_recent_ms===null||b.lead_recent_ms===undefined?'':' · marge mini '+msTxt(b.lead_recent_ms))+'.'}
function showReport(t){hl.area.hidden=false;hl.area.value=t;hl.area.focus();hl.area.select();toast('Sélectionne et copie le rapport (Ctrl+C)')}
function leadTxt(v){return v===null||v===undefined?'non mesurée':msTxt(v)}
function busLine(name,b,withLead){return name+' · tampon '+b.period_ms.toFixed(1).replace('.',',')+' ms : cycle le plus long '+msTxt(b.compute_recent_ms)+' · cycles trop longs '+b.over+(withLead?' · trous '+b.underruns+' · marge mini '+leadTxt(b.lead_recent_ms):'')+' · réveils en retard '+b.late}
function healthVerdict(a){
  var cyc=Math.min(a.head.cycles,a.stream.cycles||a.head.cycles);
  if(cyc<200)return['wait','Mesure en cours…'];
  var over=a.head.over+a.stream.over,hole=a.head.underruns,late=a.head.late+a.stream.late;
  if(!over&&!hole&&!late)return['ok','Tout va bien : aucun cycle n’a dépassé son temps depuis le lancement.'];
  if(!over&&!hole)return['warn',late+' réveil'+(late>1?'s':'')+' en retard (Windows relance le fil audio parfois trop tard), mais '+(a.head.lead_min_ms===null?'la marge du casque n’est pas mesurée.':'aucun trou mesuré dans le casque : ça ne s’entend pas forcément.')+' Si ça craque quand même, regarde « Rattrapages par source ».'];
  var why=[];
  if(over){var w=a.head.over>=a.stream.over?a.head:a.stream,nm=a.head.over>=a.stream.over?'casque':'vocal';why.push(over+' cycle'+(over>1?'s':'')+' trop long'+(over>1?'s':'')+' : le calcul a pris plus de temps que le tampon (dernière fois : '+nm+', '+msTxt(w.last_over.ms)+', étape la plus lente : '+hstageName(w.last_over.stage)+').')}
  if(hole)why.push(hole+' trou'+(hole>1?'s':'')+' dans le casque : la carte son a manqué de données (jusqu’à '+msTxt(a.head.worst_deficit_ms)+' de manque). Windows a relancé le fil audio trop tard, ce n’est pas un calcul trop long.');
  return['bad',why.join(' ')]}
function renderHealth(st){
  if(!hl)return;var a=st.audio_health;hl.last={a:a,load:st.load,drift:st.drift};
  var v=healthVerdict(a);if(hl.verdict.textContent!==v[1]){hl.verdict.textContent=v[1]}hl.verdict.className='verdict '+v[0];setGauge(a.head,Math.min(a.head.cycles,a.stream.cycles||a.head.cycles));
  hl.head.textContent=busLine('Casque',a.head,true);hl.stream.textContent=busLine('Vocal',a.stream,false);renderDrift(st.drift||[]);
  var worstH=a.head.worst,worstS=a.stream.worst;
  HSTAGE.forEach(function(s){var r=hl.rows[s[0]];r.head.textContent=msTxt(a.head.stages_ms[s[0]]);r.stream.textContent=msTxt(a.stream.stages_ms[s[0]]);r.head.className=s[0]===worstH&&a.head.compute_recent_ms>0.001?'n worst':'n';r.stream.className=s[0]===worstS&&a.stream.compute_recent_ms>0.001?'n worst':'n'})}
function driftCell(r){return r.catchups+' rattrapage'+(r.catchups>1?'s':'')+' ('+Math.round(r.dropped_ms)+' ms jetés) · file '+r.left_min_ms.toFixed(0)+' à '+r.left_max_ms.toFixed(0)+' ms'+(r.underruns?' · '+r.underruns+' manque'+(r.underruns>1?'s':''):'')}
function renderDrift(list){
  var key=JSON.stringify(list);if(key===hl.dkey)return;hl.dkey=key;hl.dbody.textContent='';
  list.forEach(function(d){hl.dbody.appendChild(h('tr',{},[h('th',{scope:'row',text:d.name}),h('td',{class:'n',text:driftCell(d.readers.head)}),h('td',{class:'n',text:driftCell(d.readers.stream)})]))})}
function healthReport(x){
  if(!x)return'Aucune mesure.';var a=x.a,L=['Soriq : rapport audio'];
  ['head','stream'].forEach(function(k){var b=a[k];L.push((k==='head'?'Casque':'Vocal')+' : tampon '+b.period_ms.toFixed(2)+' ms ; cycles '+b.cycles+' ; lents (plus de la moitié du tampon) '+b.slow+' ; cycles trop longs '+b.over+' ; trous '+b.underruns+(b.lead_min_ms===null?'':' (manque max '+b.worst_deficit_ms.toFixed(2)+' ms ; marge mini '+b.lead_min_ms.toFixed(2)+' ms depuis le lancement, '+b.lead_recent_ms.toFixed(2)+' sur 10 s)')+' ; réveils en retard '+b.late+' (1,5 à 2,5 périodes '+b.late_hist[0]+' / 2,5 à 4 : '+b.late_hist[1]+' / 4 à 8 : '+b.late_hist[2]+' / plus : '+b.late_hist[3]+') ; cycle max '+b.compute_max_ms.toFixed(2)+' ms (récent '+b.compute_recent_ms.toFixed(2)+') ; écart max entre cycles '+b.gap_max_ms.toFixed(2)+' ms (récent '+b.gap_recent_ms.toFixed(2)+')'+(b.last_over?' ; dernière coupure '+b.last_over.ms.toFixed(2)+' ms, étape '+hstageName(b.last_over.stage):''))});
  L.push('Étapes, le plus long sur 10 s (ms), casque / vocal :');
  HSTAGE.forEach(function(s){L.push('  '+s[1]+' : '+a.head.stages_ms[s[0]].toFixed(2)+' / '+a.stream.stages_ms[s[0]].toFixed(2))});
  L.push('Rattrapages par source (depuis le lancement) :');
  (x.drift||[]).forEach(function(d){L.push('  '+d.name+' : casque '+driftCell(d.readers.head)+' ('+d.readers.head.ppm.toFixed(0)+' ppm) / vocal '+driftCell(d.readers.stream)+' ('+d.readers.stream.ppm.toFixed(0)+' ppm)')});
  if(x.load)L.push('Charge : casque '+x.load.head_pct.toFixed(1)+' %, vocal '+x.load.stream_pct.toFixed(1)+' %, total '+x.load.process_pct.toFixed(1)+' % d’un cœur ; retard rattrapé '+x.load.catchups+' fois');
  return L.join('\n')}

/* ---- sorties : bloc fixe à droite ---- */
var outs=null;
function renderOut(st){
  if(!outs){var box=$('outs');box.textContent='';outs={};
    var cols=h('div',{class:'dockmeters'});
    outs.keys=OBS_ON?['head','stream','obs']:['head','stream'];
    outs.keys.forEach(function(k){var i=h('i'),v=h('span',{class:'db pill',text:'−∞ dBFS'}),t3=h('h3');t3.appendChild(icon(k==='head'?GLYPH.headset:STREAM_ICON,28));t3.appendChild(h('span',{text:k==='head'?'Casque':k==='obs'?'Live':'Vocal'}));
      cols.appendChild(h('div',{class:'dockcol'},[t3,h('div',{class:'metwrap dockmw'},[h('div',{class:'vm','aria-hidden':'true','title':k==='head'?'Ce que tu entends':k==='obs'?'Ce qui part vers ton logiciel de stream':'Ce qui part vers tes potes (Discord, appels)'},[i]),meterScale(DOCK_SCALE,-60,0,0,200)]),v]));outs[k]={i:i,v:v}});
    box.appendChild(cols);
    var cut=h('button',{class:'btn danger mutebtn cutall',type:'button','aria-pressed':'false','aria-label':'Tout couper : casque, vocal et live de toutes les sources'});cut.appendChild(icon(MUTE_ICON,20));cut.t=h('span',{text:'Tout couper'});cut.appendChild(cut.t);
    cut.addEventListener('click',function(){
      var list=outs.sources||[];if(!list.length)return;
      var allCut=list.every(function(x){return x.head_mute&&x.stream_mute});
      var jobs=list.map(function(x){var q;
        if(!allCut){outs.saved[x.id]=[!!x.head_mute,!!x.stream_mute];q={head_mute:1,stream_mute:1}}
        else{var o=outs.saved[x.id]||[false,false];q={head_mute:o[0]?1:0,stream_mute:o[1]?1:0}}
        return send('POST','/v1/sources/'+x.id+'/sends',q).catch(function(){})});
      Promise.all(jobs).then(refreshNow)});
    box.appendChild(cut);outs.cut=cut;outs.saved={};
    var why=h('button',{class:'btn whybtn',type:'button',id:'why-btn',text:'Pourquoi on ne m’entend pas ?'});why.addEventListener('click',openDiag);box.appendChild(why);
    var lim=h('button',{class:'btn limbtn',type:'button','aria-pressed':'true',text:'Limiteur',title:'Protège tes oreilles et ton live contre les pics'});lim.addEventListener('click',function(){send('POST','/v1/master',{limiter_on:'toggle'}).then(refreshNow).catch(function(){})});
    var val=h('span',{class:'val'});var sl=slider({min:-12,max:0,step:.5,value:-1,label:'Plafond du limiteur (dBFS)',onLive:function(v){val.textContent=fmt(v)},onInput:function(v){send('POST','/v1/master',{limiter_ceiling_db:v}).catch(function(){})}});
    box.appendChild(h('div',{class:'card'},[h('div',{class:'row'},[lim,sl,val])]));outs.lim=lim;outs.sl=sl;outs.val=val;
    outs.vol={};var vrows=[];
    [['head','out_head_db','Volume du casque','Casque'],['stream','out_stream_db','Volume du vocal','Vocal']].concat(OBS_ON?[['obs','out_obs_db','Volume du live','Live']]:[]).forEach(function(k){
      var v=h('span',{class:'val',text:'0,0 dB'});
      var sl2=slider({min:-60,max:12,step:.5,value:0,label:k[2]+' (dB)',onLive:function(x){v.textContent=fmt(x)+' dB'},onInput:function(x){var q={};q[k[1]]=x;send('POST','/v1/master',q).catch(function(){})}});
      sl2.addEventListener('dblclick',function(){sl2.setValue(0);v.textContent='0,0 dB';var q={};q[k[1]]=0;send('POST','/v1/master',q).catch(function(){})});
      outs.vol[k[0]]={sl:sl2,v:v,key:k[1]};
      vrows.push(h('div',{class:'row volrow'},[h('span',{class:'vlab',text:k[3]}),sl2,v]))});
    box.appendChild(h('div',{class:'card volcard'},[h('h3',{class:'volh',text:'Volume général des sorties'})].concat(vrows)));
    var prs=h('select',{class:'setsel profsel',id:'dock-prof','aria-label':'Charger un profil'});
    prs.addEventListener('change',function(){if(prs.value)loadProfile(prs.value)});
    outs.prof={card:h('div',{class:'card volcard profcard'},[h('h3',{class:'volh',text:'Profil'}),prs]),sel:prs,key:null};
    outs.prof.card.hidden=true;box.appendChild(outs.prof.card);
    buildDuck(box);
    outs.hb={};
    function hbToggle(key,txt,aria){var b=h('button',{class:'btn hbtog',type:'button','aria-pressed':'false','aria-label':aria,text:txt});b.addEventListener('click',function(){var q={};q[key]='toggle';send('POST','/v1/master',q).then(refreshNow).catch(function(){})});return b}
    function hbSlider(key,lab,aria,min,max,step,unit,def){
      var v=h('span',{class:'val',text:''});
      var sl3=slider({min:min,max:max,step:step,value:def,label:aria,onLive:function(x){v.textContent=numTxt(x,unit)},onInput:function(x){var q={};q[key]=x;send('POST','/v1/master',q).catch(function(){})}});
      sl3.addEventListener('dblclick',function(){sl3.setValue(def);v.textContent=numTxt(def,unit);var q={};q[key]=def;send('POST','/v1/master',q).catch(function(){})});
      outs.hb[key]={sl:sl3,v:v,unit:unit};return h('div',{class:'hbrow'},[h('span',{class:'vlab',text:lab}),sl3,v])}
    var tb=hbToggle('head_bass_on','Booster de basses','Booster de basses dans le casque'),tl=hbToggle('head_level_on','Égalisation du niveau sonore','Égalisation du niveau sonore dans le casque');
    outs.hb.bassOn=tb;outs.hb.levelOn=tl;
    var hbd=h('details',{class:'card volcard hbcard'},[h('summary',{class:'volh',text:'Renfort du casque',title:'Seulement dans ton casque. Remplace les améliorations Windows, que Soriq contourne.'}),
      tb,hbSlider('head_bass_db','Force','Force des basses du casque (dB)',0,12,.5,'dB',6),hbSlider('head_bass_hz','Fréq.','Fréquence des basses du casque (Hz)',40,250,5,'Hz',80),
      tl,hbSlider('head_level_pct','Force','Force de l’égalisation du niveau sonore (%)',0,100,5,'%',60)]);
    try{if(localStorage.getItem('soriq-open-hb')==='1')hbd.open=true}catch(e){}
    hbd.addEventListener('toggle',function(){try{localStorage.setItem('soriq-open-hb',hbd.open?'1':'0')}catch(e){}});
    box.appendChild(hbd);
    var hs=$('health-slot');outs.load=h('p',{class:'hint',id:'load'});hs.appendChild(outs.load);buildHealth(hs)}
  if(st.load){outs.load.textContent='Charge du moteur (mesurée) : casque '+st.load.head_pct.toFixed(1).replace('.',',')+' %, vocal '+st.load.stream_pct.toFixed(1).replace('.',',')+' %, total '+st.load.process_pct.toFixed(1).replace('.',',')+' % d’un cœur.'+(st.load.catchups>0?' Retard rattrapé '+st.load.catchups+' fois depuis le lancement (après un à-coup, le moteur jette le retard accumulé au lieu de le garder).':'')}
  if(st.audio_health)renderHealth(st);
  paintProfSel();paintDuck(st);
  outs.sources=st.sources;var allCut=st.sources.length>0&&st.sources.every(function(x){return x.head_mute&&x.stream_mute});outs.cut.setAttribute('aria-pressed',allCut?'true':'false');outs.cut.t.textContent=allCut?'Tout rétablir':'Tout couper';outs.cut.setAttribute('aria-label',allCut?'Tout rétablir : casque, vocal et live comme avant':'Tout couper : casque, vocal et live de toutes les sources');
  outs.keys.forEach(function(k){var d=toDb(st.written_peak[k]||0);setVMeter(outs[k].i,d);outs[k].v.textContent=dbTxt(d)});
  if(st.master){outs.lim.setAttribute('aria-pressed',st.master.limiter_on?'true':'false');outs.lim.classList.toggle('on',!!st.master.limiter_on);outs.sl.setValue(st.master.limiter_ceiling_db);outs.keys.forEach(function(k){var o=outs.vol[k],d=st.master[o.key];if(typeof d==='number'){o.sl.setValue(d);if(!o.sl.busy())o.v.textContent=fmt(d)+' dB'}});if(!outs.sl.busy())outs.val.textContent=fmt(st.master.limiter_ceiling_db);
    [['bassOn','head_bass_on'],['levelOn','head_level_on']].forEach(function(p){var b=outs.hb[p[0]],on=!!st.master[p[1]];b.setAttribute('aria-pressed',on?'true':'false');b.classList.toggle('on',on)});
    ['head_bass_db','head_bass_hz','head_level_pct'].forEach(function(k){var o=outs.hb[k],d=st.master[k];if(o&&typeof d==='number'){o.sl.setValue(d);if(!o.sl.busy())o.v.textContent=numTxt(d,o.unit)}})}}

/* ---- ducking : la musique baisse quand tu parles ---- */
function buildDuck(box){
  function toggle(key,text,aria){var b=h('button',{class:'btn hbtog',type:'button','aria-pressed':'false','aria-label':aria,text:text});b.addEventListener('click',function(){var q={};q[key]='toggle';send('POST','/v1/master',q).then(refreshNow).catch(function(){})});return b}
  var dk={sl:{},tracks:{},key:null};
  function row(key,lab,aria,min,max,step,def,show){
    var v=h('span',{class:'val'});
    var sl=slider({min:min,max:max,step:step,value:def,label:aria,onLive:function(x){v.textContent=show(x)},onInput:function(x){var q={};q[key]=x;send('POST','/v1/master',q).catch(function(){})}});
    sl.addEventListener('dblclick',function(){sl.setValue(def);v.textContent=show(def);var q={};q[key]=def;send('POST','/v1/master',q).catch(function(){})});
    dk.sl[key]={sl:sl,v:v,show:show};return h('div',{class:'hbrow duckrow'},[h('span',{class:'vlab',text:lab}),sl,v])}
  dk.on=toggle('duck_on','Baisser la musique quand je parle','Baisser la musique quand je parle');
  dk.head=toggle('duck_head','Aussi dans mon casque','Baisser aussi la musique dans mon casque');
  dk.live=h('span',{class:'ducklive',text:'en cours'});dk.live.hidden=true;
  dk.state=h('span',{class:'duckstate',text:''});
  dk.list=h('div',{class:'ducklist',role:'group','aria-label':'Pistes qui baissent quand tu parles'});
  var card=h('details',{class:'card volcard hbcard duckcard',id:'duck-card'},[h('summary',{class:'volh',title:'La musique baisse toute seule quand tu parles, puis remonte.'},[h('span',{text:'Ducking'}),dk.state,dk.live]),
    dk.on,
    h('p',{class:'hint',text:'Pistes qui baissent :'}),dk.list,
    row('duck_db','Baisse','Force de la baisse (dB)',3,30,1,12,function(x){return '−'+Math.round(x)+' dB'}),
    row('duck_threshold_db','Seuil','Niveau de voix qui déclenche la baisse (dB)',-60,-10,1,-35,function(x){return String(Math.round(x)).replace('-','−')+' dB'}),
    row('duck_release_ms','Remontée','Temps pour remonter après ta voix (secondes)',100,3000,100,600,function(x){return (x/1000).toFixed(1).replace('.',',')+' s'}),
    dk.head,
    h('p',{class:'hint',text:'Si la musique ne baisse pas, descends le seuil. Si elle baisse pour un bruit, monte-le.'})]);
  try{if(localStorage.getItem('soriq-open-duck')==='1')card.open=true}catch(e){}
  card.addEventListener('toggle',function(){try{localStorage.setItem('soriq-open-duck',card.open?'1':'0')}catch(e){}});
  outs.duck=dk;box.appendChild(card)}
function paintDuck(st){
  var dk=outs&&outs.duck,m=st.master;if(!dk||!m)return;
  [['on','duck_on'],['head','duck_head']].forEach(function(p){var b=dk[p[0]],on=!!m[p[1]];b.setAttribute('aria-pressed',on?'true':'false');b.classList.toggle('on',on)});
  dk.state.textContent=m.duck_on?'allumé':'éteint';dk.live.hidden=!(m.duck_on&&typeof m.duck_gain==='number'&&m.duck_gain<.9);
  Object.keys(dk.sl).forEach(function(k){var o=dk.sl[k],v=m[k];if(typeof v==='number'){o.sl.setValue(v);if(!o.sl.busy())o.v.textContent=o.show(v)}});
  var tr=(st.sources||[]).filter(function(x){return x.kind==='app'||x.kind==='device'||x.kind==='test'});
  var key=tr.map(function(x){return x.id+':'+x.name}).join('|');
  if(key!==dk.key){dk.key=key;dk.list.textContent='';dk.tracks={};
    tr.forEach(function(x){var b=h('button',{class:'btn chip routebtn duckchip',type:'button','aria-pressed':'false','aria-label':'Baisser quand je parle : '+x.name,text:x.name});
      b.addEventListener('click',function(){send('POST','/v1/sources/'+x.id+'/sends',{duck:'toggle'}).then(refreshNow).catch(function(){})});dk.tracks[x.id]=b;dk.list.appendChild(b)});
    if(!tr.length)dk.list.appendChild(h('p',{class:'hint',text:'Ajoute d’abord ta musique dans le Mixeur.'}))}
  tr.forEach(function(x){var b=dk.tracks[x.id];if(!b)return;b.setAttribute('aria-pressed',x.duck?'true':'false');b.classList.toggle('on',!!x.duck)})}

/* ---- profils : des réglages à charger selon le live ---- */
var prof={list:[],active:'',max:16,ver:0},profBusy=false,profDel='';
function setProfiles(r){
  var key=JSON.stringify([r.profiles,r.active]),old=JSON.stringify([prof.list,prof.active]);
  prof.list=r.profiles||[];prof.active=r.active||'';prof.max=r.max||16;
  if(key!==old){prof.ver++;setKey=''}}
function loadProfiles(){if(profBusy||restarting)return;profBusy=true;api('GET','/v1/profiles').then(setProfiles).catch(function(){}).then(function(){profBusy=false})}
function profCall(path,name,body,done){
  return api('POST','/v1/profiles/'+path,{name:name},body).then(function(r){setProfiles(r);if(done)toast(done,true);refreshNow()}).catch(function(e){toast('Refusé : '+e.message);throw e})}
function loadProfile(name){profCall('load',name,null,'Profil « '+name+' » chargé').catch(function(){})}
function paintProfSel(){
  var p=outs&&outs.prof;if(!p)return;
  var key=JSON.stringify([prof.list,prof.active]);if(key===p.key)return;p.key=key;
  p.card.hidden=!prof.list.length;p.sel.textContent='';
  if(!prof.active)p.sel.appendChild(h('option',{value:'',text:'Choisir un profil'}));
  prof.list.forEach(function(n){var o=h('option',{value:n,text:n});if(n===prof.active)o.selected=true;p.sel.appendChild(o)})}
function saveFile(name,text){
  var a=h('a',{href:URL.createObjectURL(new Blob([text],{type:'text/plain;charset=utf-8'})),download:'Soriq - '+name.replace(/[\\/:*?"<>|]+/g,'-')+'.soriq'});
  document.body.appendChild(a);a.click();setTimeout(function(){URL.revokeObjectURL(a.href);a.remove()},1000)}
function exportProfile(name){api('GET','/v1/profiles/export',{name:name}).then(function(r){saveFile(name||'mes réglages',r.file);toast('Fichier enregistré dans tes téléchargements',true)}).catch(function(e){toast('Refusé : '+e.message)})}
function importProfile(file){
  if(!file)return;
  if(file.size>262144){toast('Fichier trop gros pour un profil Soriq');return}
  var base=file.name.replace(/\.(soriq|txt)$/i,'').replace(/\.soriq$/i,'').replace(/^Soriq - /i,'').replace(/ \(\d+\)$/,'').trim().slice(0,28)||'Importé';
  file.text().then(function(text){
    var name=base,i=2,have=prof.list.map(function(n){return n.toLowerCase()});while(have.indexOf(name.toLowerCase())>=0)name=base+' '+(i++);
    profCall('import',name,text,'Profil « '+name+' » ajouté. Clique sur « Charger » pour l’appliquer.').catch(function(){})})}
function profPanel(panel,st){
  var p=h('div',{class:'panel setp',id:'prof-panel'},[sethead(ICO_LAYERS,'Profils','pink'),h('p',{class:'hint',text:'Un profil garde tes volumes, tes sorties, tes effets, tes égaliseurs, ton soundboard et ton ducking. Fais-en un par type de live.'})]);
  prof.list.forEach(function(n,i){
    var btns;
    if(profDel===n){
      var yes=h('button',{class:'btn danger',type:'button',id:'prof-yes-'+i,text:'Oui, supprimer'}),no=h('button',{class:'btn',type:'button',id:'prof-no-'+i,text:'Annuler'});
      yes.addEventListener('click',function(){profDel='';profCall('delete',n,null,'Profil supprimé').catch(function(){})});
      no.addEventListener('click',function(){profDel='';setKey='';renderSettings(st)});btns=[yes,no]}
    else{
      var load=h('button',{class:'btn primary profload',type:'button',id:'prof-load-'+i,'aria-label':'Charger le profil '+n,text:'Charger'});load.addEventListener('click',function(){loadProfile(n)});
      var up=h('button',{class:'btn',type:'button',id:'prof-up-'+i,'aria-label':'Mettre à jour le profil '+n+' avec tes réglages actuels',title:'Remplace ce profil par tes réglages actuels',text:'Mettre à jour'});up.addEventListener('click',function(){profCall('save',n,null,'Profil « '+n+' » mis à jour').catch(function(){})});
      var ex=h('button',{class:'btn',type:'button',id:'prof-ex-'+i,'aria-label':'Exporter le profil '+n,text:'Exporter'});ex.addEventListener('click',function(){exportProfile(n)});
      var del=h('button',{class:'btn hkdel',type:'button',id:'prof-del-'+i,'aria-label':'Supprimer le profil '+n,title:'Supprimer',text:'✕'});del.addEventListener('click',function(){profDel=n;setKey='';renderSettings(st);$('prof-no-'+i).focus()});
      btns=[load,up,ex,del]}
    p.appendChild(h('div',{class:'profrow'},[h('div',{class:'profname'},[h('b',{text:n}),n===prof.active?h('small',{text:'Chargé en dernier'}):null]),h('div',{class:'btnrow'},btns)]))});
  var name=h('input',{type:'text',class:'setsel',id:'prof-name',maxlength:'30',placeholder:'Nom du profil (Jeu, Discussion…)','aria-label':'Nom du nouveau profil',autocomplete:'off'});name.value=profDraft;
  name.addEventListener('input',function(){profDraft=name.value});
  var add=h('button',{class:'btn primary',type:'button',id:'prof-add',text:'Enregistrer mes réglages'});
  function doAdd(){var n=name.value.trim();if(!n){toast('Donne un nom au profil');name.focus();return}
    if(prof.list.some(function(x){return x.toLowerCase()===n.toLowerCase()})){toast('Ce nom existe déjà : utilise « Mettre à jour » sur sa ligne');return}
    profCall('save',n,null,'Profil « '+n+' » enregistré').then(function(){profDraft='';setKey=''}).catch(function(){})}
  add.addEventListener('click',doAdd);name.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();doAdd()}});
  p.appendChild(h('div',{class:'profnew'},[name,add]));
  panel.appendChild(p);
  var file=h('input',{type:'file',id:'prof-file',accept:'.soriq,.txt',class:'sr-file','aria-hidden':'true',tabindex:'-1'});file.addEventListener('change',function(){importProfile(file.files[0]);file.value=''});
  var imp=h('button',{class:'btn',type:'button',id:'prof-import',text:'Importer un fichier'});imp.addEventListener('click',function(){file.click()});
  var all=h('button',{class:'btn',type:'button',id:'prof-export-now',text:'Exporter mes réglages actuels'});all.addEventListener('click',function(){exportProfile('')});
  panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_LAYERS,'Partager','cyan'),h('p',{class:'hint',text:'Envoie le fichier à un pote, ou garde-le comme sauvegarde. Charger un profil ne rallume jamais ton micro si tu l’as coupé. Les plugins VST3 ne sont pas dans les profils.'}),h('div',{class:'btnrow'},[imp,all,file])]))}
var profDraft='';

/* ---- « Pourquoi on ne m’entend pas ? » : écoute 4 secondes, puis cherche la panne ---- */
var diag=null;
function closeDiag(){if(!diag)return;var d=diag;diag=null;clearInterval(d.timer);document.removeEventListener('keydown',d.keys,true);d.root.remove();if(d.back&&d.back.focus&&document.contains(d.back))d.back.focus()}
function openDiag(){
  if(diag||news||wiz||tour)return;
  var body=h('div',{class:'newslist diagbody',tabindex:'0','aria-live':'polite'}),foot=h('div',{class:'newsfoot'});
  var panel=h('div',{class:'newspanel diagpanel',role:'dialog','aria-modal':'true','aria-labelledby':'diag-title'},[h('div',{class:'newshead'},[h('p',{class:'kicker',text:'Diagnostic'}),h('h2',{id:'diag-title',text:'Pourquoi on ne m’entend pas ?'})]),body,foot]);
  var root=h('div',{class:'newswrap'},[panel]);
  diag={root:root,body:body,foot:foot,back:document.activeElement,keys:trapKeys(panel,closeDiag),timer:0};
  document.body.appendChild(root);document.addEventListener('keydown',diag.keys,true);listen()}
function diagFoot(again){
  var f=diag.foot;f.textContent='';
  if(again){var r=h('button',{class:'btn',type:'button',id:'diag-again',text:'Refaire le test'});r.addEventListener('click',listen);f.appendChild(r)}
  var c=h('button',{class:'btn news-main',type:'button',id:'diag-close',text:'Fermer'});c.addEventListener('click',closeDiag);f.appendChild(c);c.focus()}
function listen(){
  var d=diag;if(!d)return;clearInterval(d.timer);
  var bar=h('i'),left=h('b',{class:'diagcount',text:'4'});
  d.body.textContent='';d.body.appendChild(h('p',{class:'diagsay',text:'Parle normalement, comme en live.'}));d.body.appendChild(h('div',{class:'meter diagmeter','aria-hidden':'true'},[bar]));d.body.appendChild(h('p',{class:'hint'},[h('span',{text:'J’écoute encore '}),left,h('span',{text:' s'})]));
  diagFoot(false);
  var seen={input:-120,out:-120,st:null},t0=Date.now(),busy=false;
  d.timer=setInterval(function(){
    var el=Date.now()-t0;left.textContent=String(Math.max(1,Math.ceil((4000-el)/1000)));
    if(el>=4000){clearInterval(d.timer);if(!seen.st){d.body.textContent='';d.body.appendChild(diagItem({bad:true,t:'Le moteur ne répond pas',x:'Redémarre Soriq, puis refais le test.'}));diagFoot(true)}else showDiag(seen);return}
    if(busy)return;busy=true;
    api('GET','/v1/state').then(function(st){
      seen.st=st;var mic=(st.sources||[]).filter(function(x){return x.id===0})[0];
      if(mic){var lv=srcDb(mic);seen.input=Math.max(seen.input,lv);setMeterDb(bar,lv)}
      if(st.master&&st.master.mic_out>0)seen.out=Math.max(seen.out,toDb(st.master.mic_out))}).catch(function(){}).then(function(){busy=false})},150)}
/* la liste des pannes trouvées, la plus probable d’abord ; « fix » répare en un clic */
function diagnose(seen){
  var st=seen.st,m=st.master||{},r=st.routing||{},lost=st.lost||[],out=[];
  var mic=(st.sources||[]).filter(function(x){return x.id===0})[0];
  function isLost(role){return lost.some(function(l){return l.role===role})}
  function sends(q){return function(){return send('POST','/v1/sources/0/sends',q)}}
  function master(q){return function(){return send('POST','/v1/master',q)}}
  function goAudio(){return function(){closeDiag();setTab='audio';setKey='';showPage('reglages',true);return Promise.resolve()}}
  if(!mic||isLost('mic'))return[{bad:true,t:'Ton micro est débranché',x:'Rebranche-le : Soriq le reprend tout seul. Tu peux aussi en choisir un autre.',fix:goAudio(),b:'Choisir un micro'}];
  if(mic.stream_mute)out.push({bad:true,t:'Ton micro est coupé',x:'Les autres ne t’entendent pas tant que « Couper » est allumé sur le vocal de ton micro.',fix:sends({stream_mute:0}),b:'Réactiver mon micro'});
  if(seen.input<-60){out.push({bad:true,t:'Soriq ne reçoit aucun son de ton micro',x:'Vérifie le bouton mute du micro ou de ta carte son, son gain, l’alimentation fantôme pour un micro XLR, et dans Windows : Paramètres › Confidentialité › Microphone. Vérifie aussi que le bon micro est choisi.',fix:goAudio(),b:'Choisir le micro'});return out}
  if(!mic.stream_mute&&mic.stream_db<=-40)out.push({bad:true,t:'Le volume de ton micro est presque à zéro',x:'Le curseur « Vocal » de ton micro est à '+fmt(mic.stream_db)+' dB.',fix:sends({stream_db:0}),b:'Remettre à 0 dB'});
  if(OBS_ON&&mic.to_stream===false)out.push({bad:true,t:'Ta voix ne part pas dans le vocal',x:'« Vocal » est décoché sur la ligne « Part vers » de ton micro.',fix:sends({to_stream:1}),b:'Envoyer au vocal'});
  if(OBS_ON&&mic.to_obs===false)out.push({bad:true,t:'Ta voix ne part pas dans le live',x:'« Live » est décoché sur la ligne « Part vers » de ton micro.',fix:sends({to_obs:1}),b:'Envoyer au live'});
  if(typeof m.out_stream_db==='number'&&m.out_stream_db<=-40)out.push({bad:true,t:'Le volume général du vocal est presque à zéro',x:'Il est à '+fmt(m.out_stream_db)+' dB, dans le bloc Sorties.',fix:master({out_stream_db:0}),b:'Remettre à 0 dB'});
  if(OBS_ON&&typeof m.out_obs_db==='number'&&m.out_obs_db<=-40)out.push({bad:true,t:'Le volume général du live est presque à zéro',x:'Il est à '+fmt(m.out_obs_db)+' dB, dans le bloc Sorties.',fix:master({out_obs_db:0}),b:'Remettre à 0 dB'});
  if(isLost('stream'))out.push({bad:true,t:'La sortie vocal est introuvable',x:'Le câble virtuel du vocal a disparu. Rebranche-le ou choisis-en un autre.',fix:goAudio(),b:'Ouvrir les réglages'});
  else if(r.stream&&!r.obs_device)out.push({bad:true,t:'La sortie vocal n’est pas un câble virtuel',x:'Elle est réglée sur « '+r.stream+' » : tes potes et ton logiciel de stream ne peuvent pas t’écouter par là.',fix:goAudio(),b:'Choisir un câble'});
  if(isLost('obs'))out.push({bad:true,t:'La sortie live est introuvable',x:'Le 2e câble virtuel a disparu. Rebranche-le ou choisis-en un autre.',fix:goAudio(),b:'Ouvrir les réglages'});
  if(seen.out<-60&&!isLost('stream')){
    var f=mic.fx||{};
    if(f.gate_on&&typeof f.gate_threshold_db==='number'&&seen.input<f.gate_threshold_db+3)out.push({bad:true,t:'L’anti-bruit coupe ta voix',x:'Son seuil ('+fmt(f.gate_threshold_db)+' dB) est plus haut que ta voix ('+fmt(seen.input)+' dB). Baisse le seuil dans la page Voix, ou éteins-le.',fix:function(){return send('POST','/v1/sources/0/fx',{gate_on:0})},b:'Éteindre l’anti-bruit'});
    else out.push({bad:true,t:'Ta voix entre, mais rien ne sort après les effets',x:'Éteins un par un les effets de la page Voix et tes plugins VST3 pour trouver le coupable.',fix:function(){closeDiag();showPage('voix',true);return Promise.resolve()},b:'Ouvrir la page Voix'})}
  if(seen.input<-40)out.push({bad:false,t:'Ton micro envoie un son très faible',x:'Monte le gain sur le micro, ta carte son ou dans les réglages son de Windows.'});
  return out}
function diagItem(it){
  var box=h('div',{class:'diagitem'+(it.bad?' bad':it.ok?' ok':' warn')},[h('b',{text:it.t}),h('span',{class:'txt',text:it.x})]);
  if(it.fix){var b=h('button',{class:'btn diagfix',type:'button',text:it.b});b.addEventListener('click',function(){b.disabled=true;it.fix().then(function(){if(!diag)return;b.textContent='Fait';refreshNow()}).catch(function(){b.disabled=false})});box.appendChild(b)}
  return box}
function showDiag(seen){
  var d=diag;if(!d)return;var list=diagnose(seen),r=seen.st.routing||{};
  d.body.textContent='';
  if(!list.some(function(x){return x.bad})){
    var where=r.obs?'Dans Discord, choisis « '+(r.obs_device||r.stream)+' » comme micro. Dans ton logiciel de stream, « '+(r.obs_other_end||r.obs)+' ».':'Dans Discord et dans ton logiciel de stream, choisis « '+(r.obs_device||r.stream)+' » comme micro.';
    d.body.appendChild(diagItem({ok:true,t:'Côté Soriq, ta voix part bien',x:where+' Vérifie aussi que tu n’es pas en sourdine là-bas.'}))}
  list.forEach(function(it){d.body.appendChild(diagItem(it))});
  diagFoot(true)}

/* ---- Vue Avancée : tranches, routage, rack d'effets ---- */
var RACK=[
 ['nr_on','Voix nette (IA)','vocal et live seulement · +20 ms',[['nr_amount_pct','Force',0,100,5,'%']]],
 ['voice_on','Changeur de voix','vocal et live · +50 ms',[['voice_pitch_st','Hauteur',-12,12,.5,'demi-tons'],['voice_formant_st','Timbre',-6,6,.5,'demi-tons']],'voice'],
 ['gate_on','Anti-bruit (gate)','coupe le bruit entre les mots',[['gate_threshold_db','Seuil',-90,0,1,'dBFS'],['gate_attack_ms','Attaque',.1,100,.1,'ms'],['gate_release_ms','Relâchement',5,2000,5,'ms'],['gate_range_db','Atténuation',-90,0,1,'dB']],'calib'],
 ['eq_on','Égaliseur','3 bandes',[['eq_low_db','Graves',-18,18,.5,'dB'],['eq_mid_db','Médiums',-18,18,.5,'dB'],['eq_mid_hz','Fréquence des médiums',200,8000,10,'Hz'],['eq_high_db','Aigus',-18,18,.5,'dB']]],
 ['comp_on','Compresseur','voix plus régulière',[['comp_threshold_db','Seuil',-60,0,1,'dBFS'],['comp_ratio','Force',1,20,.5,':1'],['comp_attack_ms','Attaque',.1,200,.1,'ms'],['comp_release_ms','Relâchement',5,2000,5,'ms'],['comp_makeup_db','Gain de compensation',0,24,.5,'dB']]],
 ['echo_on','Écho','répétitions',[['echo_time_ms','Délai entre répétitions',20,1000,10,'ms'],['echo_feedback_pct','Répétitions',0,90,5,'%'],['echo_mix_pct','Quantité',0,100,5,'%'],['echo_damp_pct','Aigus adoucis',0,100,5,'%']],'echo'],
 ['reverb_on','Réverb','écho de salle',[['reverb_mix_pct','Quantité',0,100,5,'%'],['reverb_size_pct','Taille de la salle',0,100,5,'%'],['reverb_damp_pct','Aigus adoucis',0,100,5,'%'],['reverb_predelay_ms','Attente avant l’écho',0,200,5,'ms']],'room']
];
function numTxt(v,u){return String(Math.round(v*100)/100).replace('.',',').replace('-','−')+' '+u}
function setVMeter(el,d,top){el.style.height=Math.max(0,Math.min(100,(d+60)/(60+(top||0))*100)).toFixed(1)+'%';el.className=d>-3?'clip':d>-12?'warn':''}
function vfader(o){ /* {id,key,aria,label} */
  var val=h('span',{class:'db',text:'0,0 dB'});
  function push(d){var q={};q[o.key]=d;send('POST','/v1/sources/'+o.id+'/sends',q).catch(function(){})}
  var sl=dbslider({label:o.aria,onLive:function(d){val.textContent=fmt(d)+' dB'},onInput:push});
  sl.setAttribute('aria-orientation','vertical');
  sl.addEventListener('dblclick',function(){sl.zero();val.textContent='0,0 dB';push(0)});
  var col=h('div',{class:'fcol'},[h('span',{class:'lab',text:o.label}),faderBox(sl),val]);
  return {col:col,sl:sl,val:val}}
var advKey='',advs=[],advEqId=null;
/* mini courbe d'égaliseur d'une tranche : 5 bandes de la piste (mêmes formules que le moteur), ou les 3 bandes du micro */
function miniEq(){
  var svg=document.createElementNS(NSV,'svg');svg.setAttribute('viewBox','0 0 200 70');svg.setAttribute('aria-hidden','true');svg.setAttribute('focusable','false');svg.setAttribute('class','eqmini');
  var g=document.createElementNS(NSV,'path');g.setAttribute('class','eqgrid');g.setAttribute('d','M0 35H200M50 0V70M100 0V70M150 0V70');svg.appendChild(g);
  var c=document.createElementNS(NSV,'path');c.setAttribute('class','eqline');svg.appendChild(c);
  var dots=[0,1,2,3,4].map(function(){var d=document.createElementNS(NSV,'circle');d.setAttribute('r','3.6');d.setAttribute('class','eqdot');svg.appendChild(d);return d});
  function X(f){return 200*Math.log(f/20)/Math.log(1000)}function Y(d){return 35-Math.max(-15,Math.min(15,d))/15*30}
  return {svg:svg,setTeq:function(t){var db=[],hz=[];for(var i=0;i<5;i++){db.push(t['teq_b'+(i+1)+'_db']||0);hz.push(t['teq_b'+(i+1)+'_hz']||TEQ_BANDS[i][3])}
      var d='';for(var k=0;k<=60;k++){var f=20*Math.pow(1000,k/60);d+=(k?'L':'M')+X(f).toFixed(1)+' '+Y(teqResp(db,hz,f)).toFixed(1)}
      c.setAttribute('d',d);dots.forEach(function(e,i){e.setAttribute('cx',X(hz[i]).toFixed(1));e.setAttribute('cy',Y(db[i]).toFixed(1));e.style.display=''});svg.setAttribute('class','eqmini'+(t.teq_on?'':' off'))},
    setFx:function(f){var xs=[X(100),X(1000),X(8000)],ys=[f.eq_low_db||0,f.eq_mid_db||0,f.eq_high_db||0].map(Y);
      c.setAttribute('d','M0 '+ys[0].toFixed(1)+'C'+(xs[0]+20)+' '+ys[0].toFixed(1)+' '+(xs[1]-30)+' '+ys[1].toFixed(1)+' '+xs[1].toFixed(1)+' '+ys[1].toFixed(1)+'S'+(xs[2]-20)+' '+ys[2].toFixed(1)+' '+xs[2].toFixed(1)+' '+ys[2].toFixed(1)+'L200 '+ys[2].toFixed(1));
      dots.forEach(function(e,i){if(i<3){e.setAttribute('cx',xs[i].toFixed(1));e.setAttribute('cy',ys[i].toFixed(1))}else e.style.display='none'});svg.setAttribute('class','eqmini'+(f.eq_on?'':' off'))}}}
var OBS_ON=false,VOD_ON=false;
/* « Part vers » : où va cette source, vocal et/ou live. Seulement quand une 2e sortie (live) est configurée. */
function routeRow(s,suffix){
  var row=h('div',{class:'routerow',role:'group','aria-label':'Où part '+s.name+suffix},[h('span',{class:'lab',text:'Part vers'})]);row.b={};
  [['to_stream','Vocal','le vocal (Discord, appels, jeu…)','Envoyer au vocal'],['to_obs','Live','le live (ton logiciel de stream)','Envoyer au live'],['to_vod','VOD','la VOD (ta rediffusion)','Garder dans la VOD']].forEach(function(p){
    var b=h('button',{class:'btn chip routebtn',type:'button','aria-pressed':'true','aria-label':p[3]+' : '+s.name+suffix,title:'Envoie cette source vers '+p[2]+' ou non.'+(p[0]==='to_stream'?' Le casque n’est pas touché.':''),text:p[1]});
    b.addEventListener('click',function(){var q={};q[p[0]]='toggle';send('POST','/v1/sources/'+s.id+'/sends',q).then(refreshNow).catch(function(){})});
    row.b[p[0]]=b;row.appendChild(b)});
  row.hidden=true;return row}
function paintRoute(row,s){if(!row)return;row.hidden=!(OBS_ON||VOD_ON);row.b.to_obs.hidden=!OBS_ON;row.b.to_vod.hidden=!VOD_ON;row.classList.toggle('three',OBS_ON&&VOD_ON);['to_stream','to_obs','to_vod'].forEach(function(k){var on=s[k]!==false,b=row.b[k];b.setAttribute('aria-pressed',on?'true':'false');b.classList.toggle('on',on)})}
function buildAdv(s){
  var a={id:s.id,fx:!!s.fx,samples:null,running:false};
  var meter=h('i'),lvl=h('span',{class:'db',text:'−∞'});a.meter=meter;a.lvl=lvl;
  var fh=vfader({id:s.id,key:'head_db',aria:'Casque — '+s.name+' (vue avancée)',label:'Casque'}),fs=vfader({id:s.id,key:'stream_db',aria:'Vocal — '+s.name+' (vue avancée)',label:'Vocal'});
  a.fh=fh;a.fs=fs;
  function mute(key,label){var b=h('button',{class:'btn danger mutebtn',type:'button','aria-pressed':'false','aria-label':'Couper '+label+' — '+s.name+' (vue avancée)'});b.appendChild(icon(MUTE_ICON,18));b.t=h('span',{text:'Couper '+label});b.appendChild(b.t);
    b.addEventListener('click',function(){var q={};q[key]='toggle';send('POST','/v1/sources/'+s.id+'/sends',q).then(refreshNow).catch(function(){})});return b}
  a.mh=mute('head_mute','casque');a.ms=mute('stream_mute','vocal');
  var who=whoOf(s);
  var parts=[h('div',{class:'cardhead'},[who,kebab(s,' (vue avancée)',who)])];
  if(s.kind==='app'){a.other=otherNote(s);parts.push(a.other.el)}
  /* égaliseur : courbe de la piste (applications, périphériques) ou des 3 bandes du micro */
  if(s.teq||s.fx){a.mini=miniEq();
    var eb=h('button',{class:'eqbtn',type:'button','aria-label':s.teq?'Ouvrir l’égaliseur : '+s.name+' (vue avancée)':'Égaliseur du micro : ouvrir la page Voix'},[h('span',{class:'eqlab',text:'Égaliseur'}),a.mini.svg]);
    eb.addEventListener('click',function(){if(s.teq)toggleAdvEq(a);else showPage('voix',true)});a.eqbtn=eb;parts.push(eb)}
  parts.push(h('div',{class:'faders'},[h('div',{class:'fcol metcol'},[h('span',{class:'lab',text:'Entrée'}),h('div',{class:'metwrap mw2'},[h('div',{class:'vm vm2','aria-hidden':'true'},[meter]),faderScale()]),lvl]),fh.col,fs.col]),h('div',{class:'mutes'},[a.mh,a.ms]),(a.route=routeRow(s,' (vue avancée)')));
  a.strip=h('div',{class:'strip chan2','data-adv-source':String(s.id)},parts);
  if(s.teq)a.teq=buildTeq(s,true);
  /* chaîne d'effets (micro) : une case par effet, dans l'ordre du signal */
  if(s.fx){
    a.tog={};var flow=h('ol',{class:'fxflow','aria-label':'Ordre des effets : '+s.name});
    flow.appendChild(h('li',{class:'fxnode end'},[h('span',{text:'Micro'})]));
    VMODS.forEach(function(m){
      if(m.vst||!m.on)return;
      var b=h('button',{class:'fxchip',type:'button','aria-pressed':'false','aria-label':'Marche — '+m.t+', '+s.name+' (vue avancée)'},[h('span',{class:'fxico'},[icon(m.ic,22)]),h('b',{text:m.t})]);
      b.addEventListener('click',function(){var q={};q[m.on]='toggle';send('POST','/v1/sources/'+s.id+'/fx',q).then(refreshNow).catch(function(){})});a.tog[m.on]=b;
      flow.appendChild(h('li',{class:'fxnode '+(m.tone||'')},[h('div',{class:'fxcell'},[b,h('small',{class:'fxsub',text:m.sub})])]))});
    flow.appendChild(h('li',{class:'fxnode end'},[h('span',{text:'Vocal et live'})]));
    var go=h('button',{class:'btn pinkout',type:'button',text:'Régler les effets (page Voix)'});go.addEventListener('click',function(){showPage('voix',true)});
    var mon=h('div',{class:'fxmon'},[h('p',{class:'fxh',text:'Dans ton casque'}),
      monitorSwitch(s,'fx_voice_monitor_on','Retour voix','Dans ton casque aussi, à la place de ta voix directe : ton casque a +50 ms de retard tant que c’est allumé.',a.tog),
      monitorSwitch(s,'fx_monitor_on','Retour écho et réverb','Dans ton casque aussi (ta voix directe y reste instantanée).',a.tog)]);
    a.rack=h('div',{class:'card rackcard fxcard','data-adv-rack':String(s.id)},[h('h3',{text:s.name}),flow,h('p',{class:'hint',text:'Ton casque suit le même chemin, sans Voix nette ni changeur de voix (réservés au vocal et au live).'}),mon,go])}
  return a}
function toggleAdvEq(a){
  var box=$('adv-eq');
  if(advEqId===a.id){advEqId=null;box.hidden=true;box.textContent='';return}
  advEqId=a.id;box.textContent='';
  var x=h('button',{class:'btn',type:'button',text:'Fermer','aria-label':'Fermer l’égaliseur : '+a.name});x.addEventListener('click',function(){toggleAdvEq(a)});
  box.appendChild(h('div',{class:'eqdhead'},[h('h3',{text:'Égaliseur : '+a.name}),x]));box.appendChild(a.teq.root);box.hidden=false}
function updateAdv(a,s){
  paintRoute(a.route,s);a.strip.classList.toggle('off',!!s.offline);a.strip.classList.toggle('unplug',!!s.lost);if(a.other)a.other.update(s);
  var d=srcDb(s);setVM2(a.meter,d);a.lvl.textContent=d<=-90?'−∞':d.toFixed(0).replace('-','−');
  [[a.fh,'head_db'],[a.fs,'stream_db']].forEach(function(p){p[0].sl.setDb(s[p[1]]);if(!p[0].sl.busy())p[0].val.textContent=fmt(s[p[1]])+' dB'});
  a.mh.setAttribute('aria-pressed',s.head_mute?'true':'false');a.ms.setAttribute('aria-pressed',s.stream_mute?'true':'false');
  if(a.mini){if(s.teq)a.mini.setTeq(s.teq);else if(s.fx)a.mini.setFx(s.fx)}
  if(a.teq&&s.teq)a.teq.update(s.teq);
  if(a.fx&&s.fx){for(var k in a.tog){var on=!!s.fx[k];a.tog[k].setAttribute('aria-pressed',on?'true':'false');a.tog[k].classList.toggle('on',on)}}
  if(a.samples)a.samples.push(d)}
function renderAdv(st){
  var list=st.sources;
  var key=list.map(function(s){return s.id+':'+s.name+':'+(s.fx?1:0)+(s.teq?1:0)+(s.has_icon?1:0)}).join('|');
  if(key!==advKey){advKey=key;var box=$('adv-strips');box.textContent='';advs=list.map(buildAdv);
    advs.forEach(function(a,i){a.name=list[i].name;box.appendChild(a.strip)});restoreFocus();
    if(advEqId!==null){var keep=advs.filter(function(a){return a.id===advEqId&&a.teq})[0];var db=$('adv-eq');db.textContent='';db.hidden=true;var id=advEqId;advEqId=null;if(keep&&id===keep.id)toggleAdvEq(keep)}
    var rk=$('adv-rack');rk.textContent='';var any=false;advs.forEach(function(a){if(a.rack){any=true;rk.appendChild(a.rack)}});
    if(!any)rk.appendChild(h('div',{class:'empty',text:'Aucune source avec effets : le moteur n’a trouvé aucun micro.'}))}
  list.forEach(function(s,i){updateAdv(advs[i],s)});}

/* ---- ajouter une source (application, jeu ou périphérique) ---- */
var addMode='app',loadSeq=0;
var ADD_HELP={
 app:'Soriq capte le son de l’appli, qui continue de jouer sur Windows. Pour ne pas l’entendre en double, mets sa sortie Windows sur un périphérique que tu n’écoutes pas (Paramètres › Son › Mélangeur de volume).',
 dev:'Micro, câble virtuel, carte son… Soriq mixe ce périphérique comme les autres sources (sans les effets de voix, réservés au micro).'};
var candKey='',lastAuto=null;
function loadCandidates(silent){
  var mine=++loadSeq,box=$('add-list'),app=addMode==='app';
  $('add-help').textContent=ADD_HELP[addMode];$('h-add').textContent=app?'Applications et jeux détectées':'Périphériques audio disponibles';
  api('GET',app?'/v1/apps':'/v1/devices').then(function(r){
    if(mine!==loadSeq)return;
    var list=app?r.apps:r.devices;
    var ign=lastAuto&&lastAuto.ignored?lastAuto.ignored:[];
    var key=addMode+JSON.stringify([list.map(function(c){return[c.key,c.name,c.added,c.active]}),ign]);
    if(key===candKey&&box.childNodes.length)return;                       // rien n'a changé : on ne touche pas à la liste (pas de clignotement, le focus reste)
    candKey=key;
    var fk=document.activeElement&&document.activeElement.dataset?document.activeElement.dataset.ckey:'';
    box.textContent='';
    if(!list.length){box.appendChild(h('div',{class:'empty',text:app?'Aucune application ne joue de son. Lance Spotify, Discord ou ton jeu : elle apparaît ici.':'Aucun périphérique audio trouvé.'}));return}
    list.forEach(function(c){
      var b=h('button',{class:'btn',type:'button','aria-label':(c.added?'Déjà ajoutée : ':'Ajouter ')+c.name,text:c.added?'Déjà ajoutée':'Ajouter'});
      b.dataset.ckey=c.key;
      if(c.added)b.disabled=true;
      b.addEventListener('click',function(){b.disabled=true;send('POST','/v1/sources/add',{kind:app?'app':'device',key:c.key,name:c.name}).then(function(){refreshNow();loadCandidates()}).catch(function(){b.disabled=false})});
      var ignored=app&&!c.added&&ign.indexOf(c.name.toLowerCase())>=0;
      var sub=app?(c.active?'joue du son · ':'silencieuse · ')+'processus '+c.key:(c.active?'disponible':'inactif');
      var txt=h('div',null,[h('b',{text:c.name}),h('small',{class:c.active?'live':'idle',text:sub+(ignored?' · retirée à la main : l’ajout automatique l’ignore':'')})]);
      var act=[b];
      if(ignored){var fb=h('button',{class:'btn',type:'button',text:'Réautoriser','aria-label':'Réautoriser l’ajout automatique de '+c.name});fb.addEventListener('click',function(){autoStamp=Date.now();send('POST','/v1/auto_add',{forget:c.name.toLowerCase()}).then(function(r){autoStamp=Date.now();renderAuto(r);loadCandidates()}).catch(function(){})});act.unshift(fb)}
      box.appendChild(h('div',{class:'addrow',role:'listitem'},[h('div',{class:'who'},[app?avatar(c.name,c.icon||''):glyphBox(c.name,'device'),txt]),h('div',{class:'addact'},act)]))});
    if(fk){var again=box.querySelector('[data-ckey="'+fk.replace(/"/g,'')+'"]');if(again&&!again.disabled)again.focus()}
  }).catch(function(e){if(silent===true||mine!==loadSeq||String(e.message)==='401')return;box.textContent='';candKey='';box.appendChild(h('div',{class:'empty',text:'Liste indisponible pour l’instant : '+e.message}))})}
function setAddMode(m){addMode=m;$('add-app').setAttribute('aria-pressed',m==='app'?'true':'false');$('add-dev').setAttribute('aria-pressed',m==='dev'?'true':'false');loadCandidates()}
$('add-app').addEventListener('click',function(){setAddMode('app')});
$('add-dev').addEventListener('click',function(){setAddMode('dev')});
$('add-refresh').addEventListener('click',function(){candKey='';loadCandidates()});
/* la liste se met à jour toute seule : les applications toutes les 2 s, les périphériques toutes les 5 s (le bouton « Actualiser » reste, au cas où) */
var candTick=0;setInterval(function(){candTick++;if(document.hidden)return;if(addMode==='app'||candTick%3===0)loadCandidates(true)},2000);

/* ---- ajout automatique des applications qui jouent du son ---- */
var autoKey='',autoStamp=0;   // autoStamp : instant du dernier changement fait ici ; un état demandé AVANT ne doit pas le défaire (le bouton ne clignote pas)
var AUTO_HELP_OFF='Ajoute toute seule les applications qui jouent du son, avec leurs réglages. Désactivé par défaut.';
var AUTO_HELP_ON='Activé : une appli qui joue du son depuis 2 secondes est ajoutée. Les logiciels de stream (OBS, Streamlabs, Meld Studio…) ne le sont jamais. Une appli retirée à la main ne revient pas.';
function renderAuto(a){
  var box=$('auto-box');lastAuto=a;
  if(!a){box.hidden=true;return}
  var key=JSON.stringify([a.on,a.limit,a.ignored]);if(key===autoKey)return;autoKey=key;
  box.hidden=false;var t=$('auto-toggle');t.setAttribute('aria-pressed',a.on?'true':'false');t.classList.toggle('on',!!a.on);
  $('auto-help').textContent=a.on?AUTO_HELP_ON:AUTO_HELP_OFF;
  $('auto-limit').hidden=!(a.on&&a.limit);
  var ib=$('auto-ign-box'),il=$('auto-ign');il.textContent='';ib.hidden=!a.ignored.length;
  a.ignored.forEach(function(x){var b=h('button',{class:'btn',type:'button',text:'Réautoriser '+x,'aria-label':'Réautoriser '+x});b.addEventListener('click',function(){autoStamp=Date.now();send('POST','/v1/auto_add',{forget:x}).then(function(r){autoStamp=Date.now();renderAuto(r)}).catch(function(){})});il.appendChild(b)});
  if(a.ignored.length>1){var all=h('button',{class:'btn',type:'button',text:'Tout réautoriser'});all.addEventListener('click',function(){autoStamp=Date.now();send('POST','/v1/auto_add',{forget:'all'}).then(function(r){autoStamp=Date.now();renderAuto(r)}).catch(function(){})});il.appendChild(all)}}
/* ---- pistes mémorisées : applications présentes à la fermeture, pas encore revenues ---- */
var waitKey='',waitStamp=0;
function renderWaiting(w){
  var box=$('wait-box');
  if(!w||!w.length){box.hidden=true;waitKey='';$('wait-list').textContent='';return}
  var key=JSON.stringify(w);if(key===waitKey)return;waitKey=key;box.hidden=false;var l=$('wait-list');l.textContent='';
  w.forEach(function(x){var b=h('button',{class:'btn',type:'button',text:'Oublier la piste '+x,'aria-label':'Oublier la piste '+x});b.addEventListener('click',function(){waitStamp=Date.now();send('POST','/v1/waiting/forget',{name:x}).then(function(r){waitStamp=Date.now();renderWaiting(r.waiting)}).catch(function(){})});l.appendChild(b)})}
$('auto-toggle').addEventListener('click',function(){autoStamp=Date.now();send('POST','/v1/auto_add',{on:'toggle'}).then(function(r){autoStamp=Date.now();renderAuto(r);loadCandidates()}).catch(function(){})});


/* ---- plugins VST3 sur le micro (4 emplacements) ---- */
var vstAsked=false,vstKey='',vstData=null,vstPlugins=null,vstOpen={},vstPick={},vstStamp=0;
function vstBase(i){return '/v1/vst/slots/'+i}
function vstDo(i,q){vstStamp=Date.now();return send('POST',vstBase(i),q).then(function(r){vstStamp=Date.now();renderVst(r,true);return r})}
function vstFmt(v){return (Math.round(v*1000)/10).toFixed(1).replace('.',',')+' %'}
function vstLoadPlugins(rescan){return api('GET','/v1/vst/plugins',rescan?{rescan:'1'}:null).then(function(r){vstPlugins=r.plugins;vstKey='';if(vstData)renderVst(vstData,true)}).catch(function(){})}
function vstSlotCard(s){
  var i=s.i,card=h('div',{class:'vstslot',role:'group','aria-label':'Emplacement '+(i+1)});
  var title=s.state==='empty'?'Emplacement '+(i+1)+' · libre':'Emplacement '+(i+1)+' · '+(s.name||s.file);
  var ttl=h('div',{class:'vstt'},[h('h3',{text:title})]),head=h('div',{class:'vsthead'},[h('span',{class:'vstnum','aria-hidden':'true',text:String(i+1)}),ttl]);card.appendChild(head);
  card.classList.add('st-'+s.state);if(s.state==='ok'&&!s.on)card.classList.add('off');
  if(s.state==='empty'){
    ttl.appendChild(h('p',{class:'sub',text:'Choisis un plugin dans la liste.'}));
    var list=vstPlugins||[];
    if(!list.length){card.appendChild(h('p',{class:'warn',text:vstPlugins===null?'Recherche des plugins…':'Aucun plugin VST3 trouvé. Ouvre « Où chercher les plugins » plus bas pour ajouter un dossier.'}));return card}
    var sel=h('select',{'aria-label':'Plugin pour l’emplacement '+(i+1)});
    list.forEach(function(p,k){var o=h('option',{value:String(k),text:p.name});sel.appendChild(o)});
    sel.value=vstPick[i]!==undefined?String(vstPick[i]):'0';sel.addEventListener('change',function(){vstPick[i]=parseInt(sel.value,10)});
    var go=h('button',{class:'btn',type:'button',text:'Charger'});
    var bar=h('div',{class:'bar'},[sel,go]);card.appendChild(bar);
    go.addEventListener('click',function(){
      var p=list[parseInt(sel.value,10)];if(!p)return;go.disabled=true;
      api('GET','/v1/vst/classes',{path:p.path}).then(function(r){
        var cl=r.classes||[];
        if(cl.length<=1){go.disabled=false;return vstDo(i,{path:p.path,effect:cl.length?cl[0].index:0,effect_name:cl.length?cl[0].name:''})}
        go.disabled=false;sel.hidden=true;go.hidden=true;
        var s2=h('select',{'aria-label':'Effet à charger dans ce fichier'});cl.forEach(function(c){s2.appendChild(h('option',{value:String(c.index),text:c.name+(c.vendor?' — '+c.vendor:'')}))});
        var g2=h('button',{class:'btn',type:'button',text:'Charger cet effet'});
        g2.addEventListener('click',function(){var c=cl.filter(function(x){return String(x.index)===s2.value})[0]||cl[0];g2.disabled=true;vstDo(i,{path:p.path,effect:c.index,effect_name:c.name}).catch(function(){g2.disabled=false})});
        bar.appendChild(h('span',{class:'warn',text:'Ce fichier contient '+cl.length+' effets :'}));bar.appendChild(s2);bar.appendChild(g2)
      }).catch(function(e){go.disabled=false;if(String(e.message)==='401')return;vstDo(i,{path:p.path}).catch(function(){})})});   // l'examen des effets a échoué : on laisse l'emplacement montrer l'erreur (Réessayer / Retirer)
    return card}
  if(s.state==='loading'){ttl.appendChild(h('p',{class:'sub',text:'Chargement du plugin… (vérifié à part avant d’être ouvert)'}));return card}
  var subTxt=(s.vendor?s.vendor+' · ':'')+s.file+(s.state==='ok'?' · '+s.params+' réglage'+(s.params>1?'s':''):'');
  ttl.appendChild(h('p',{class:'sub',text:subTxt}));
  if(s.state==='error'){
    card.appendChild(h('p',{class:'err',role:'alert',text:s.error||'Ce plugin n’a pas pu être chargé.'}));
    var b1=h('button',{class:'btn',type:'button',text:'Réessayer'});b1.addEventListener('click',function(){vstDo(i,{retry:'1'}).catch(function(){})});
    var b2=h('button',{class:'btn',type:'button',text:'Retirer'});b2.addEventListener('click',function(){vstDo(i,{clear:'1'}).catch(function(){})});
    card.appendChild(h('div',{class:'bar'},[b1,b2]));return card}
  var bar2=h('div',{class:'bar'});
  var on=h('button',{class:'btn marche'+(s.on?' on':''),type:'button','aria-pressed':s.on?'true':'false','aria-label':'Plugin '+(s.name||s.file)+' actif'},[icon(ICO_POW,18),document.createTextNode(s.on?'Actif':'Coupé')]);
  on.addEventListener('click',function(){vstDo(i,{on:'toggle'}).catch(function(){})});head.appendChild(on);
  var hd=h('button',{class:'btn chip',type:'button','aria-pressed':s.head?'true':'false','aria-label':'Aussi dans mon casque',text:'Aussi dans mon casque'});
  hd.addEventListener('click',function(){vstDo(i,{head:'toggle'}).catch(function(){})});bar2.appendChild(hd);
  var pr=h('button',{class:'btn',type:'button','aria-expanded':vstOpen[i]?'true':'false',text:vstOpen[i]?'Masquer les réglages':'Réglages'});
  pr.addEventListener('click',function(){vstOpen[i]=!vstOpen[i];vstKey='';if(vstData)renderVst(vstData,true)});bar2.appendChild(pr);
  if(s.editor){var ed=h('button',{class:'btn',type:'button',text:s.editor_open?'Fermer la fenêtre du plugin':'Fenêtre du plugin'});
    ed.addEventListener('click',function(){vstStamp=Date.now();send('POST',vstBase(i)+'/editor',{open:s.editor_open?'0':'1'}).then(function(r){vstStamp=Date.now();renderVst(r,true)}).catch(function(){})});bar2.appendChild(ed)}
  var rm=h('button',{class:'btn',type:'button',text:'Retirer','aria-label':'Retirer '+(s.name||s.file)});rm.addEventListener('click',function(){delete vstOpen[i];vstDo(i,{clear:'1'}).catch(function(){})});bar2.appendChild(rm);
  card.appendChild(bar2);
  if(s.head){card.appendChild(h('p',{class:'warn',text:s.head_ready?(s.latency_ms>0?'Dans ton casque : retard de '+String(s.latency_ms).replace('.',',')+' ms ajouté par ce plugin (en plus de celui des autres plugins cochés).':'Dans ton casque : ce plugin n’ajoute pas de retard.'):'Préparation de la version casque…'}))}
  else if(s.latency_ms>0){card.appendChild(h('p',{class:'warn',text:'Ce plugin ajoute '+String(s.latency_ms).replace('.',',')+' ms au vocal et au live (pas à ton casque).'}))}
  if(s.error)card.appendChild(h('p',{class:'err',role:'alert',text:s.error}));
  if(vstOpen[i]){var box=h('div',{class:'vstparams'});card.appendChild(box);vstLoadParams(i,box)}
  return card}
function vstLoadParams(i,box){
  api('GET',vstBase(i)+'/params').then(function(r){
    box.textContent='';var ps=r.params||[];
    if(!ps.length){box.appendChild(h('p',{class:'warn',text:'Ce plugin n’expose aucun réglage : utilise sa fenêtre.'}));return}
    ps.forEach(function(p){
      var val=h('span',{text:(p.text||vstFmt(p.v))+(p.units&&p.text.indexOf(p.units)<0?' '+p.units:'')});
      var sl=slider({min:0,max:1,step:p.steps>0?1/p.steps:0.001,value:p.v,label:p.title,onInput:function(v){send('POST',vstBase(i)+'/param',{id:p.id,v:v}).catch(function(){})},onLive:function(v){val.textContent=vstFmt(v)}});
      box.appendChild(h('div',{class:'vstparam'},[h('b',{text:p.title}),sl,val]))})
  }).catch(function(e){box.textContent='';box.appendChild(h('p',{class:'err',text:'Réglages indisponibles : '+e.message}))})}
function renderVst(v,force){
  var sec=$('sec-vst');vstData=v;
  if(!v){sec.hidden=true;return}
  sec.hidden=false;
  if(vstPlugins===null&&!vstAsked){vstAsked=true;vstLoadPlugins(false)}   // seulement quand le moteur a des plugins VST3 (sinon la route n'existe pas : une erreur dans la console)
  var key=JSON.stringify([v.notice,v.dirs,v.slots,vstPlugins&&vstPlugins.length]);
  if(!force&&key===vstKey)return;
  var focus=document.activeElement&&document.activeElement.closest&&document.activeElement.closest('#sec-vst');   // une liste qui se déroule ne doit pas être refermée par la mise à jour
  if(!force&&focus&&(document.activeElement.tagName==='SELECT'||document.activeElement.tagName==='INPUT'))return;
  vstKey=key;
  var nt=$('vst-note');nt.hidden=!v.notice;$('vst-note-t').textContent=v.notice||'';
  var box=$('vst-slots');box.textContent='';v.slots.forEach(function(s){box.appendChild(vstSlotCard(s))});
  var dl=$('vst-dirs');dl.textContent='';
  v.dirs.forEach(function(d){var row=h('div',{class:'d'},[h('span',{text:d.path+(d.user?'':' (habituel)')})]);
    if(d.user){var b=h('button',{class:'btn',type:'button',text:'Retirer','aria-label':'Retirer le dossier '+d.path});b.addEventListener('click',function(){send('POST','/v1/vst/folders',{remove:d.path}).then(function(r){renderVst(r,true);vstLoadPlugins(true)}).catch(function(){})});row.appendChild(b)}
    dl.appendChild(row)})}
$('vst-note-ok').addEventListener('click',function(){send('POST','/v1/vst/dismiss').then(function(r){renderVst(r,true)}).catch(function(){})});
$('vst-dir-add').addEventListener('click',function(){var inp=$('vst-dir-in'),p=inp.value.trim();if(!p)return;send('POST','/v1/vst/folders',{add:p}).then(function(r){inp.value='';renderVst(r,true);vstLoadPlugins(true)}).catch(function(){})});
$('vst-rescan').addEventListener('click',function(){vstLoadPlugins(true)});


/* ---- section « Dans OBS » : ce que chaque piste envoie dans le stream (le mode d'emploi OBS est dans l'assistant) ---- */
var obsKey='';
function obsDeviceText(s,routing){
  if(s.kind==='test')return 'Signal de test interne (aucun périphérique)';
  if(s.kind==='mic'&&/^soundboard$/i.test(s.orig_name))return 'Pads de Soriq (aucun périphérique)';
  if(s.kind==='mic')return routing&&routing.mic?routing.mic:'micro de Soriq';
  if(s.kind==='device')return s.orig_name;
  if(s.kind==='app')return 'Application « '+s.orig_name+' » (son pris avant ta sortie Windows)';
  return s.orig_name}
function obsState(s){
  if(s.stream_mute)return{t:'Coupé',off:true};
  if(s.stream_db<=-59)return{t:'Silence',off:true};
  if(OBS_ON&&s.to_obs===false)return{t:s.to_stream===false?'Nulle part (ni vocal ni live)':'Pas dans le live',off:true};
  if(OBS_ON&&s.to_stream===false)return{t:'Live seulement ('+fmt(s.stream_db)+' dB)',off:false};
  return{t:(OBS_ON?'Vocal et live (':'Dans le vocal (')+fmt(s.stream_db)+' dB)',off:false}}
function av(text,big){var ch=Array.from(String(text||'?').trim())[0]||'?';ch=ch.toUpperCase();return h('i',{class:'av pc'+(ch.charCodeAt(0)%5)+(big?' big':''),'data-l':ch,'aria-hidden':'true'})}
var MIX_ICON=['M6 4v16','M12 4v16','M18 4v16','M4 9h4','M10 15h4','M16 8h4'];

/* ---- Stream : niveaux réels de chaque source dans le stream ---- */
function renderObs(st){
  var sec=$('sec-obs'),r=st.routing;
  if(!r){sec.hidden=true;return}
  sec.hidden=false;
  var key=JSON.stringify([r,st.sources.map(function(s){return[s.id,s.name,s.orig_name,s.kind,s.stream_mute,Math.round(s.stream_db*2),s.to_stream,s.to_obs,s.to_vod]})]);
  if(key===obsKey)return;obsKey=key;
  var box=$('obs-body');box.textContent='';
  $('obs-intro').textContent=r.obs?'Ce que reçoit ton logiciel de stream, source par source. « Part vers » (sur chaque carte) choisit si une source va dans le vocal, le live ou les deux.':'Ce que reçoit ton logiciel de stream, source par source.';
  var tb=h('tbody');
  st.sources.forEach(function(s){var o=obsState(s);if(r.vod&&!o.off&&s.to_vod===false)o={t:o.t+' · pas dans la VOD',off:false};tb.appendChild(h('tr',{},[h('td',{},[h('span',{class:'otn'},[av(s.name),h('span',{text:s.name})])]),h('td',{text:obsDeviceText(s,r)}),h('td',{class:'st'+(o.off?' off':''),text:o.t})]))});
  var panel=box;
  panel.appendChild(h('table',{'aria-label':'Pistes de Soriq et leur périphérique',class:'obstab'},[h('thead',{},[h('tr',{},[h('th',{scope:'col',text:'Piste Soriq'}),h('th',{scope:'col',text:'Périphérique ou application'}),h('th',{scope:'col',text:OBS_ON?'Dans le live ?':'Dans le vocal ?'})])]),tb]));
  panel.appendChild(h('p',{class:'hint',text:'Tout arrive mélangé sur une seule entrée de ton logiciel de stream. Une entrée par source n’est pas prévue.'}))
  panel.appendChild(vodHelp(r))}
/* VOD sans musique : comment la brancher. La 3e sortie porte le live sans les pistes retirées avec « VOD ». */
function vodHelp(r){
  var box=h('div',{class:'vodhelp',id:'vod-help'},[h('h3',{class:'sub',text:'VOD sans musique'})]);
  if(!r.vod){box.appendChild(h('p',{class:'hint',text:'Pour que ta rediffusion n’ait pas la musique, Soriq a besoin d’un câble virtuel de plus. Installe-le, puis choisis-le dans Réglages › Audio, à la ligne « Sortie VOD ».'}));
    var go=h('button',{class:'btn',type:'button',id:'vod-go',text:'Aller à Réglages › Audio'});go.addEventListener('click',function(){setTab='audio';setKey=''});box.appendChild(go);return box}
  box.appendChild(h('p',{class:'hint',text:'La VOD reçoit le live moins les pistes où « VOD » est décoché (la musique l’est d’office). Dans ton logiciel de stream, exemple avec OBS Studio :'}));
  box.appendChild(h('ol',{class:'hint vodsteps'},[
    h('li',{text:'Réglages › Sortie : passe en mode « Avancé » et coche « Piste VOD Twitch ».'}),
    h('li',{text:'Ajoute une source « Capture audio (entrée) » et choisis : '+(r.vod_other_end||r.vod)+'.'}),
    h('li',{text:'Propriétés audio avancées : la capture du live sur la piste 1 seulement, la capture VOD sur la piste 2 seulement.'})]));
  box.appendChild(h('p',{class:'hint',text:'La piste VOD Twitch existe seulement sur Twitch.'}));
  return box}

/* ---- page Voix : la chaîne d'effets du micro, molettes accessibles ---- */
var KARC=113.1,voiceKey='',voice=null;
function karcPt(a){var r=a*Math.PI/180;return (32+24*Math.cos(r)).toFixed(1)+' '+(32+24*Math.sin(r)).toFixed(1)}
function knob(o){ // {label,aria,min,max,step,unit,tone,onInput}
  var val=h('span',{class:'kv',text:'—'}),k={};
  var paintHook=null;
  var sl=slider({min:o.min,max:o.max,step:o.step,value:o.min,label:o.aria,onLive:function(v){val.textContent=numTxt(v,o.unit);paint();if(paintHook)paintHook()},onInput:o.onInput});
  var svg=document.createElementNS(NSV,'svg');svg.setAttribute('viewBox','0 0 64 64');svg.setAttribute('aria-hidden','true');svg.setAttribute('focusable','false');
  function path(c){var e=document.createElementNS(NSV,'path');e.setAttribute('d','M'+karcPt(135)+'A24 24 0 1 1 '+karcPt(405));e.setAttribute('class',c);return e}
  var tr=path('ktrack'),fl=path('kfill'),face=document.createElementNS(NSV,'circle'),tk=document.createElementNS(NSV,'line');
  face.setAttribute('cx','32');face.setAttribute('cy','32');face.setAttribute('r','16');face.setAttribute('class','kface');
  tk.setAttribute('x1','32');tk.setAttribute('y1','19');tk.setAttribute('x2','32');tk.setAttribute('y2','26');tk.setAttribute('class','ktick');
  fl.setAttribute('stroke-dasharray','0 200');
  [tr,fl,face,tk].forEach(function(n){svg.appendChild(n)});
  function pr(){var mn=parseFloat(sl.min),mx=parseFloat(sl.max),f=mx>mn?(parseFloat(sl.value)-mn)/(mx-mn):0;return Math.max(0,Math.min(1,f))}
  function paint(){var f=pr();fl.setAttribute('stroke-dasharray',(KARC*f).toFixed(1)+' 200');tk.setAttribute('transform','rotate('+(-135+270*f).toFixed(1)+' 32 32)')}
  var w=h('div',{class:'knob '+(o.tone||'')},[h('div',{class:'kdial'},[svg,sl]),h('span',{class:'kl',text:o.label}),val]),drag=null,mn=o.min,mx=o.max;
  function clampStep(v){v=Math.max(mn,Math.min(mx,v));return Math.round(v/o.step)*o.step}
  function nudge(v){v=parseFloat(clampStep(v).toFixed(4));if(v!==parseFloat(sl.value)){sl.value=v;sl.dispatchEvent(new Event('input',{bubbles:true}))}}
  w.addEventListener('pointerdown',function(e){if(e.button)return;try{w.setPointerCapture(e.pointerId)}catch(x){}drag={y:e.clientY,v:parseFloat(sl.value)};sl.focus({preventScroll:true});e.preventDefault()});
  w.addEventListener('pointermove',function(e){if(drag)nudge(drag.v+(drag.y-e.clientY)/160*(mx-mn))});
  function end(){if(!drag)return;drag=null;sl.dispatchEvent(new Event('change'))}
  w.addEventListener('pointerup',end);w.addEventListener('pointercancel',end);
  var wt=0;w.addEventListener('wheel',function(e){e.preventDefault();var n=Math.max(1,Math.round((mx-mn)*.02/o.step));nudge(parseFloat(sl.value)+(e.deltaY<0?1:-1)*n*o.step);clearTimeout(wt);wt=setTimeout(function(){sl.dispatchEvent(new Event('change'))},250)},{passive:false});
  k.el=w;k.sl=sl;k.val=val;k.unit=o.unit;k.paint=paint;k.onPaint=function(f){paintHook=f};
  k.setValue=function(v){sl.setValue(v);if(!sl.busy())val.textContent=numTxt(v,o.unit);paint()};
  paint();return k}
var ICO_NR=['M12 3l1.8 4.2L18 9l-4.2 1.8L12 15l-1.8-4.2L6 9l4.2-1.8z','M18 15l.9 2.1L21 18l-2.1.9L18 21l-.9-2.1L15 18l2.1-.9z'],ICO_SWAP=['M7 7h11','M15 4l3 3-3 3','M17 17H6','M9 14l-3 3 3 3'],ICO_GATE=['M3 12h3l2-6 3 12 2-8 1.5 2H21'],ICO_COMP=['M4 18v-4','M8 18V8','M12 18V6','M16 18v-8','M20 18v-5'],ICO_ECHO=[circ(12,12,3),circ(12,12,7),circ(12,12,10)],ICO_REV=['M3 12h2','M7 8v8','M11 5v14','M15 8v8','M19 10v4'],ICO_POW=['M12 3v9','M6.4 6.6a8 8 0 1 0 11.2 0'];
var TONES=['pink','cyan','violet','blue'];
var VMODS=[
 {on:'nr_on',t:'Voix nette (IA)',sub:'vocal et live seulement · +20 ms',ic:ICO_NR,tone:'pink',tabs:'chain',k:[['nr_amount_pct','Force',0,100,5,'%']]},
 {on:'voice_on',t:'Changeur de voix',sub:'vocal et live · +50 ms',ic:ICO_SWAP,tone:'violet',tabs:'chain voice',k:[['voice_pitch_st','Hauteur',-12,12,.5,'demi-tons'],['voice_formant_st','Timbre',-6,6,.5,'demi-tons']],pre:'voice'},
 {on:'gate_on',t:'Anti-bruit',sub:'coupe le bruit entre les mots',ic:ICO_GATE,tone:'cyan',tabs:'chain',k:[['gate_threshold_db','Seuil',-90,0,1,'dBFS'],['gate_attack_ms','Attaque',.1,100,.1,'ms'],['gate_release_ms','Relâchement',5,2000,5,'ms'],['gate_range_db','Atténuation',-90,0,1,'dB']]},
 {on:'eq_on',t:'Égaliseur 3 bandes',sub:'graves, médiums, aigus',ic:MIX_ICON,tone:'violet',tabs:'chain',eq:true,k:[['eq_low_db','Graves',-18,18,.5,'dB'],['eq_mid_db','Médiums',-18,18,.5,'dB'],['eq_mid_hz','Fréq. médiums',200,8000,10,'Hz'],['eq_high_db','Aigus',-18,18,.5,'dB']]},
 {on:'comp_on',t:'Compresseur',sub:'voix plus régulière',ic:ICO_COMP,tone:'blue',tabs:'chain',k:[['comp_threshold_db','Seuil',-60,0,1,'dBFS'],['comp_ratio','Force',1,20,.5,':1'],['comp_attack_ms','Attaque',.1,200,.1,'ms'],['comp_release_ms','Relâchement',5,2000,5,'ms'],['comp_makeup_db','Gain',0,24,.5,'dB']]},
 {vst:true},
 {on:'echo_on',t:'Écho',sub:'répétitions',ic:ICO_ECHO,tone:'cyan',tabs:'chain amb',k:[['echo_time_ms','Délai',20,1000,10,'ms'],['echo_feedback_pct','Répétitions',0,90,5,'%'],['echo_mix_pct','Quantité',0,100,5,'%'],['echo_damp_pct','Aigus adoucis',0,100,5,'%']],pre:'echo'},
 {on:'reverb_on',t:'Réverb',sub:'écho de salle',ic:ICO_REV,tone:'violet',tabs:'chain amb',k:[['reverb_mix_pct','Quantité',0,100,5,'%'],['reverb_size_pct','Taille',0,100,5,'%'],['reverb_damp_pct','Aigus adoucis',0,100,5,'%'],['reverb_predelay_ms','Attente',0,200,5,'ms']],pre:'room'}
];
var VTABS=[['chain','Chaîne'],['voice','Changer de voix'],['amb','Ambiance'],['vst','Plugins VST3']];
function eqCurve(){var svg=document.createElementNS(NSV,'svg');svg.setAttribute('viewBox','0 0 200 70');svg.setAttribute('aria-hidden','true');svg.setAttribute('focusable','false');svg.setAttribute('class','eqc');
  var g=document.createElementNS(NSV,'path');g.setAttribute('class','eqgrid');g.setAttribute('d','M0 35H200M50 0V70M100 0V70M150 0V70');
  var c=document.createElementNS(NSV,'path');c.setAttribute('class','eqline');svg.appendChild(g);svg.appendChild(c);
  var dots=[0,1,2].map(function(){var d=document.createElementNS(NSV,'circle');d.setAttribute('r','4.5');d.setAttribute('class','eqdot');svg.appendChild(d);return d});
  return {svg:svg,set:function(lo,mi,hi){var xs=[28,100,172],ys=[lo,mi,hi].map(function(db){return 35-Math.max(-18,Math.min(18,db))/18*28});
    c.setAttribute('d','M0 '+ys[0].toFixed(1)+'L'+xs[0]+' '+ys[0].toFixed(1)+'C'+(xs[0]+36)+' '+ys[0].toFixed(1)+' '+(xs[1]-36)+' '+ys[1].toFixed(1)+' '+xs[1]+' '+ys[1].toFixed(1)+'C'+(xs[1]+36)+' '+ys[1].toFixed(1)+' '+(xs[2]-36)+' '+ys[2].toFixed(1)+' '+xs[2]+' '+ys[2].toFixed(1)+'L200 '+ys[2].toFixed(1));
    dots.forEach(function(d,i){d.setAttribute('cx',xs[i]);d.setAttribute('cy',ys[i].toFixed(1))})}}}
function buildVoice(src){
  var box=$('voice-chain'),tabs=$('vtabs');box.textContent='';tabs.textContent='';
  var v={id:src.id,mods:[],pre:[],tog:{},kn:{},vst:$('sec-vst')};
  VTABS.forEach(function(t,i){var b=h('button',{class:'vtab',type:'button',role:'tab','aria-selected':i?'false':'true',tabindex:i?'-1':'0','data-vtab':t[0],text:t[1]});b.addEventListener('click',function(){pickVTab(t[0])});
    b.addEventListener('keydown',function(e){var d=e.key==='ArrowRight'?1:e.key==='ArrowLeft'?-1:0;if(!d)return;e.preventDefault();var n=VTABS[(i+d+VTABS.length)%VTABS.length][0];pickVTab(n);tabs.querySelector('[data-vtab="'+n+'"]').focus()});tabs.appendChild(b)});
  tabs.hidden=false;
  VMODS.forEach(function(m){
    if(m.vst){if(v.vst){v.vst.classList.add('vmodsec');v.vst.setAttribute('data-in','chain vst');box.appendChild(v.vst)}return}
    var on=h('button',{class:'btn marche',type:'button','aria-pressed':'false','aria-label':'Marche — '+m.t+' (page Voix)'},[icon(ICO_POW,20),h('span',{text:'Marche'})]);
    on.addEventListener('click',function(){var q={};q[m.on]='toggle';send('POST','/v1/sources/'+src.id+'/fx',q).then(refreshNow).catch(function(){})});v.tog[m.on]=on;
    var card=h('div',{class:'vmod t-'+m.tone,'data-in':m.tabs,'data-mod':m.on});
    var head=h('div',{class:'vhead'},[h('span',{class:'vico'},[icon(m.ic,30)]),h('div',{class:'vtitle'},[h('h3',{text:m.t}),h('small',{text:m.sub})])]);
    var knobs=h('div',{class:'vknobs'}),eq=null;
    if(m.eq){eq=eqCurve();knobs.appendChild(h('div',{class:'eqwrap'},[eq.svg]))}
    m.k.forEach(function(f,i){var kn=knob({label:f[1],aria:'Voix · '+m.t+' · '+f[1],min:f[2],max:f[3],step:f[4],unit:f[5],tone:TONES[(i+(m.eq?0:0))%3],onInput:function(val){var q={};q[f[0]]=val;send('POST','/v1/sources/'+src.id+'/fx',q).catch(function(){})}});
      if(eq)kn.onPaint(function(){eqSet()});v.kn[f[0]]=kn;knobs.appendChild(kn.el)});
    function eqSet(){if(eq)eq.set(parseFloat(v.kn.eq_low_db.sl.value),parseFloat(v.kn.eq_mid_db.sl.value),parseFloat(v.kn.eq_high_db.sl.value))}
    var kids=[head,knobs,on];card.appendChild(head);card.appendChild(knobs);card.appendChild(on);
    if(m.pre){var defs=m.pre==='voice'?VOICE_PRESETS:m.pre==='room'?ROOMS:ECHOES,lab=m.pre==='voice'?'Voix':m.pre==='room'?'Salle':'Écho',wrap=h('div',{class:'vpre','data-pre':m.pre,role:'group','aria-label':'Préréglages — '+m.t});
      var toQ=m.pre==='voice'?function(d){return {voice_on:d[1],voice_pitch_st:d[2],voice_formant_st:d[3]}}:m.pre==='room'?function(d){return {reverb_on:1,reverb_size_pct:d[1],reverb_damp_pct:d[2],reverb_predelay_ms:d[3],reverb_mix_pct:d[4]}}:function(d){return {echo_on:1,echo_time_ms:d[1],echo_feedback_pct:d[2],echo_mix_pct:d[3],echo_damp_pct:d[4]}};
      var isOn=m.pre==='voice'?function(d,f){return d[1]?(f.voice_on&&near(f.voice_pitch_st,d[2])&&near(f.voice_formant_st,d[3])):!f.voice_on}:m.pre==='room'?function(d,f){return f.reverb_on&&near(f.reverb_size_pct,d[1])&&near(f.reverb_damp_pct,d[2])&&near(f.reverb_predelay_ms,d[3])&&near(f.reverb_mix_pct,d[4])}:function(d,f){return f.echo_on&&near(f.echo_time_ms,d[1])&&near(f.echo_feedback_pct,d[2])&&near(f.echo_mix_pct,d[3])&&near(f.echo_damp_pct,d[4])};
      defs.forEach(function(d){var b=h('button',{class:'btn chip',type:'button','aria-pressed':'false','aria-label':'Préréglage '+lab.toLowerCase()+' : '+d[0]+' (page Voix)',text:d[0]});b.addEventListener('click',function(){send('POST','/v1/sources/'+src.id+'/fx',toQ(d)).then(refreshNow).catch(function(){})});wrap.appendChild(b);v.pre.push({btn:b,d:d,isOn:isOn})});
      card.appendChild(wrap)}
    v.mods.push({m:m,eqSet:eqSet});box.appendChild(card)});
  [['voice','fx_voice_monitor_on','Retour voix','Dans ton casque aussi, à la place de ta voix directe : ton casque a +50 ms de retard tant que c’est allumé.'],['amb','fx_monitor_on','Retour écho et réverb','Dans ton casque aussi (ta voix directe y reste instantanée).']].forEach(function(d){
    var w=h('div',{class:'vmonitor','data-in':d[0]},[monitorSwitch(src,d[1],d[2],d[3],v.tog)]);box.appendChild(w)});
  return v}
function pickVTab(t){var box=$('voice-chain');box.setAttribute('data-tab',t);$('vtabs').querySelectorAll('.vtab').forEach(function(b){var on=b.getAttribute('data-vtab')===t;b.setAttribute('aria-selected',on?'true':'false');b.tabIndex=on?0:-1})}
function renderVoice(st){
  var src=null;(st.sources||[]).forEach(function(s){if(!src&&s.fx)src=s});
  if(!src){if(voice){voice=null;voiceKey=''}$('voice-empty').hidden=false;$('vtabs').hidden=true;return}
  $('voice-empty').hidden=true;
  if(!voice||voiceKey!==String(src.id)){voiceKey=String(src.id);voice=buildVoice(src)}
  var f=src.fx;var vt=$('vtabs').querySelector('[data-vtab="vst"]');if(vt&&voice.vst)vt.hidden=voice.vst.hidden;
  for(var k in voice.tog){var on=!!f[k];voice.tog[k].setAttribute('aria-pressed',on?'true':'false');voice.tog[k].classList.toggle('on',on)}
  for(var n in voice.kn){if(typeof f[n]==='number')voice.kn[n].setValue(f[n])}
  voice.mods.forEach(function(x){if(x.m.eq)x.eqSet()});
  voice.pre.forEach(function(p){var on=!!p.isOn(p.d,f);p.btn.setAttribute('aria-pressed',on?'true':'false');p.btn.classList.toggle('on',on)})}

/* ---- page Réglages : ce que le moteur sait vraiment (rien de factice) ---- */
var setKey='';
var ICO_LAYERS=['M12 3 3 8l9 5 9-5-9-5z','M3 12.5l9 5 9-5','M3 16.5l9 5 9-5'],ICO_REFRESH=['M21 12a9 9 0 1 1-3-6.7','M21 4v5h-5'],ICO_INFO=[circ(12,12,9),'M12 11v5','M12 8h.01'];
function sethead(ic,t,cls){return h('div',{class:'sethead'},[h('span',{class:'sico '+(cls||'')},[icon(ic,30)]),h('h3',{text:t})])}
function fld(label,value){return h('div',{class:'fld'},[h('dt',{text:label}),h('dd',{text:value||'—',title:value||''})])}
function deckRow(name,state,ok,ix){return h('div',{class:'deckrow'},[av(name,true),h('div',{},[h('b',{text:name}),h('small',{class:ok?'ok':'',text:state})])])}
var setTab='audio',appCfg=null,cfgBusy=false,quitAsk=false,cfgVer=0;
var SET_TABS=[['audio','Audio'],['profiles','Profils'],['keys','Raccourcis'],['decks','Decks'],['obs','Stream'],['start','Démarrage'],['look','Apparence'],['about','À propos']];
function loadAppCfg(){if(cfgBusy)return;cfgBusy=true;api('GET','/v1/app/config').then(function(c){appCfg=c}).catch(function(){appCfg=false}).then(function(){cfgBusy=false;cfgVer++;setKey=''})}
function saveCfg(q){return api('POST','/v1/app/config',q).then(function(c){appCfg=c;return c})}   /* sans reconstruire le panneau : ce que tu viens de taper reste en place */
function lookGet(k,d){try{var v=localStorage.getItem(k);return v===null?d:v}catch(e){return d}}
function lookSet(k,v){try{localStorage.setItem(k,v)}catch(e){}}
function applyLook(){var z=parseFloat(lookGet('soriq-zoom','1'));if(!(z>=.8&&z<=1.5))z=1;document.documentElement.style.zoom=String(z);document.documentElement.classList.toggle('calm',lookGet('soriq-calm','0')==='1')}
function switchRow(label,hint,on,onToggle,id){
  var b=h('button',{class:'btn tgl',type:'button',role:'switch','aria-checked':on?'true':'false',id:id||'','aria-label':label});b.appendChild(h('span',{class:'knob','aria-hidden':'true'}));
  b.addEventListener('click',function(){var n=b.getAttribute('aria-checked')!=='true';b.setAttribute('aria-checked',n?'true':'false');onToggle(n,b)});
  return h('div',{class:'swrow'},[h('div',{},[h('b',{text:label}),h('small',{text:hint})]),b])}
function selectRow(label,list,cur,onChange,id,opt){
  var sel=h('select',{class:'setsel',id:id,'aria-label':label}),seen=false;
  if(opt&&opt.empty){var e0=h('option',{value:'',text:opt.empty});if(!cur){e0.selected=true;seen=true}sel.appendChild(e0)}
  var cab=opt&&opt.group?list.filter(isCableName):[],real=cab.length?list.filter(function(n){return !isCableName(n)}):list;
  function addOpt(n,into){var o=h('option',{value:n,text:n});if(n===cur){o.selected=true;seen=true}into.appendChild(o)}
  if(cab.length&&real.length){var g1=h('optgroup',{label:'Ton matériel'}),g2=h('optgroup',{label:'Câbles virtuels (pour Discord et ton logiciel de stream)'});real.forEach(function(n){addOpt(n,g1)});cab.forEach(function(n){addOpt(n,g2)});sel.appendChild(g1);sel.appendChild(g2)}
  else list.forEach(function(n){addOpt(n,sel)});
  if(!seen&&cur){var o=h('option',{value:cur,text:cur+' (introuvable)'});o.selected=true;sel.insertBefore(o,sel.firstChild)}
  sel.addEventListener('change',function(){onChange(sel.value)});
  return h('div',{class:'fld'},[h('label',{for:id,text:label,class:'fldl'}),sel])}
/* ---- raccourcis clavier globaux ---- */
var hkData=null,hkBusy=false,hkVer=0,hkCap=null,hkTimer=0,hkSwallow=0,hkSt=null;
var ICO_KEYS=['M3 6h18a1 1 0 0 1 1 1v10a1 1 0 0 1-1 1H3a1 1 0 0 1-1-1V7a1 1 0 0 1 1-1z','M6 10h.01','M10 10h.01','M14 10h.01','M18 10h.01','M7 14h10'];
var HK_MICRO=[['mic','Couper mon micro','Les autres ne t’entendent plus (vocal et live), ton retour casque ne change pas.'],
  ['talk','Parler tant que j’appuie','Coupe d’abord ton micro : il s’ouvre le temps que tu gardes la touche.'],
  ['hush','Couper tant que j’appuie','Ton micro se coupe le temps que tu gardes la touche, pratique pour tousser.'],
  ['cut','Tout couper','Coupe toutes les pistes. Un 2e appui remet comme avant.']];
var HK_FX=[['voice','Changeur de voix'],['preset:0',VOICE_PRESETS[0][0]],['preset:1',VOICE_PRESETS[1][0]],['preset:2',VOICE_PRESETS[2][0]],['preset:3',VOICE_PRESETS[3][0]],
  ['fx:nr_on','Voix nette (IA)'],['fx:gate_on','Anti-bruit'],['fx:eq_on','Voix claire'],['fx:comp_on','Voix régulière'],['fx:reverb_on','Réverb'],['fx:echo_on','Écho'],
  ['fx:fx_voice_monitor_on','Retour voix'],['fx:fx_monitor_on','Retour écho et réverb']];
var HK_HOLD=[['hold:preset:1',VOICE_PRESETS[1][0]],['hold:preset:2',VOICE_PRESETS[2][0]],['hold:preset:3',VOICE_PRESETS[3][0]],['hold:fx:reverb_on','Réverb'],['hold:fx:echo_on','Écho']];
var HK_TRACK=[['smute','Couper pour les autres'],['hmute','Couper dans mon casque'],['hup','Monter le volume casque'],['hdown','Baisser le volume casque'],['sup','Monter le volume vocal'],['sdown','Baisser le volume vocal'],['vocal','Envoyer dans le vocal ou non'],['live','Envoyer dans le live ou non'],['vod','Garder dans la VOD ou non'],['duck','Baisser quand je parle : oui ou non'],['solo','Solo dans mon casque']];
var HK_OUT=[['out:head_up','Monter le volume du casque'],['out:head_down','Baisser le volume du casque'],['out:stream_up','Monter le volume du vocal'],['out:stream_down','Baisser le volume du vocal'],['out:obs_up','Monter le volume du live'],['out:obs_down','Baisser le volume du live'],
  ['out:duck','Ducking : allumer ou éteindre'],['out:limiter','Limiteur'],['out:bass','Booster de basses du casque'],['out:level','Égalisation du niveau du casque']];
var HK_APP=[['show','Ouvrir Soriq','Affiche la fenêtre de Soriq.'],['audio','Redémarrer l’audio','Quand un périphérique ne répond plus.']];
var hkOpen={micro:true};
var HK_NAMES={8:'Retour arrière',9:'Tab',13:'Touche Entrée',19:'Pause',32:'Espace',33:'Page haut',34:'Page bas',35:'Fin',36:'Début',37:'Flèche gauche',38:'Flèche haut',39:'Flèche droite',40:'Flèche bas',45:'Inser',46:'Suppr',145:'Arrêt défil'};
var HK_PAD={106:'*',107:'+',109:'-',110:'.',111:'/'};
function hkKeyName(vk,typed){
  if(HK_NAMES[vk])return HK_NAMES[vk];
  if(vk>=112&&vk<=135)return 'F'+(vk-111);
  if(vk>=96&&vk<=105)return 'Pavé '+(vk-96);
  if(HK_PAD[vk])return 'Pavé '+HK_PAD[vk];
  if((vk>=48&&vk<=57)||(vk>=65&&vk<=90))return String.fromCharCode(vk);
  return typed&&typed.length===1?typed.toUpperCase():(typed||'Touche '+vk)}
function hkMods(m){return (m&2?'Ctrl + ':'')+(m&1?'Alt + ':'')+(m&4?'Maj + ':'')+(m&8?'Win + ':'')}
function hkLoad(){if(hkBusy)return;hkBusy=true;
  var none=function(){return{}};
  api('GET','/v1/hotkeys').then(function(k){return Promise.all([api('GET','/v1/pads').catch(none),api('GET','/v1/state').catch(none),api('GET','/v1/profiles').catch(none)]).then(function(r){
    hkData={items:k.items,obs:!!r[0].obs_on,vod:!!(r[1].master&&r[1].master.vod_on),profiles:(r[2]&&r[2].profiles)||[],pads:(r[0].pads||[]).map(function(x){return x.name}),tracks:(r[1].sources||[]).map(function(x){return{name:x.name,mic:x.id===0}})}})})
    .catch(function(){hkData=false}).then(function(){hkBusy=false;hkRedraw()})}
function hkRedraw(){hkVer++;setKey='';if(hkSt&&page==='reglages')renderSettings(hkSt)}
function hkStop(){if(!hkCap)return;hkCap=null;clearTimeout(hkTimer);api('POST','/v1/hotkeys/capture',{on:0}).catch(function(){});hkRedraw()}
function hkStart(action){
  hkCap={action:action,mods:0};clearTimeout(hkTimer);hkTimer=setTimeout(hkStop,14000);
  api('POST','/v1/hotkeys/capture',{on:1}).catch(function(){});hkRedraw()}
function hkSave(action,mods,vk,name){
  api('POST','/v1/hotkeys',{action:action,mods:mods,vk:vk,key:name}).then(function(k){
    if(hkData)hkData.items=k.items;
    var mine=k.items.filter(function(x){return x.action===action})[0];
    if(mine&&!mine.ok)toast('Un autre programme utilise déjà cette touche : choisis-en une autre');
    hkRedraw()}).catch(function(e){toast('Refusé : '+e.message);hkRedraw()})}
window.addEventListener('keydown',function(e){
  if(!hkCap)return;
  var mods=(e.ctrlKey?2:0)|(e.altKey?1:0)|(e.shiftKey?4:0)|(e.metaKey?8:0),vk=e.keyCode;
  if(vk===9&&!(mods&11)){hkStop();return}
  e.preventDefault();e.stopPropagation();
  if(vk===27){hkSwallow=vk;hkStop();return}
  if((vk>=16&&vk<=18)||vk===91||vk===92||vk===225){if(hkCap.mods!==mods){hkCap.mods=mods;hkRedraw()}return}
  if(e.repeat||!vk||vk===229)return;
  if(e.getModifierState&&e.getModifierState('AltGraph')&&e.key.length===1&&!/[a-z0-9]/i.test(e.key)){toast('AltGr sert à écrire des caractères : choisis une autre combinaison');return}
  var action=hkCap.action,name=hkKeyName(vk,e.key);
  hkSwallow=vk;hkCap=null;clearTimeout(hkTimer);
  hkSave(action,mods,vk,name);
  api('POST','/v1/hotkeys/capture',{on:0}).catch(function(){})},true);
window.addEventListener('keyup',function(e){if(hkSwallow&&e.keyCode===hkSwallow){hkSwallow=0;e.preventDefault();e.stopPropagation()}else if(hkCap){var m=(e.ctrlKey?2:0)|(e.altKey?1:0)|(e.shiftKey?4:0)|(e.metaKey?8:0);if(m!==hkCap.mods){hkCap.mods=m;hkRedraw()}}},true);
window.addEventListener('blur',function(){hkStop()});
function hkRow(action,label,hint,ix){
  var cur=hkData.items.filter(function(x){return x.action===action})[0],on=hkCap&&hkCap.action===action;
  var text=on?(hkCap.mods?hkMods(hkCap.mods)+'…':'Appuie sur les touches…'):cur?hkMods(cur.mods)+hkKeyName(cur.vk,cur.key):'Choisir';
  var b=h('button',{class:'btn hkkey'+(on?' listening':cur?' set':''),type:'button',id:'hk-'+ix,'aria-label':label+' : '+(on?'en attente d’une touche':cur?text:'aucun raccourci'),text:text});
  b.addEventListener('click',function(){if(on)hkStop();else hkStart(action)});
  var del=h('button',{class:'btn hkdel',type:'button',id:'hk-del-'+ix,'aria-label':'Retirer le raccourci : '+label,title:'Retirer',text:'✕'});
  if(!cur||on){del.disabled=true;del.classList.add('ghost')}
  del.addEventListener('click',function(){hkSave(action,0,0,'')});
  var left=[h('b',{text:label})];if(hint)left.push(h('small',{text:hint}));
  if(cur&&!cur.ok&&!on)left.push(h('small',{class:'hkbad',text:'Un autre programme utilise déjà cette touche : choisis-en une autre.'}));
  return h('div',{class:'hkrow'},[h('div',{class:'hkname'},left),b,del])}
function hkBound(action){return hkData.items.some(function(x){return x.action===action})}
function hkFold(key,title,hint,build,sub){
  var rows=[],count=0;
  build(function(action,label,note){if(hkBound(action))count++;rows.push(hkRow(action,label,note||'',hkN++))},rows);
  var head=[h('b',{text:title})];if(count)head.push(h('span',{class:'hkcount',text:String(count),title:'Raccourcis choisis'}));
  var kids=[h('summary',{id:'hksum-'+hkS++},head)];if(hint)kids.push(h('p',{class:'hint',text:hint}));
  var d=h('details',{class:sub?'hksub':'panel setp hkcat'},kids.concat(rows));
  if(hkOpen[key])d.open=true;
  d.addEventListener('toggle',function(){hkOpen[key]=d.open});
  d.hkCount=count;return d}
var hkN=0,hkS=0;
function hkPanels(panel){
  if(hkData===null){hkLoad();panel.appendChild(h('p',{class:'hint',text:'Chargement…'}));return}
  if(!hkData){panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_KEYS,'Raccourcis clavier','pink'),h('p',{class:'hint',text:'Les raccourcis fonctionnent avec la version installée de Soriq.'})]));return}
  hkN=0;hkS=0;
  panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_KEYS,'Raccourcis clavier','pink'),h('p',{class:'hint',text:'Ils marchent même quand ton jeu est au premier plan. Une touche donnée à Soriq n’arrive plus au jeu : prends-en une libre, par exemple F9 à F11 ou le pavé numérique.'})]));
  panel.appendChild(hkFold('micro','Micro','',function(row){HK_MICRO.forEach(function(a){row(a[0],a[1],a[2])})}));
  panel.appendChild(hkFold('fx','Voix et effets','Chaque touche allume puis éteint. Pour un préréglage de voix, un 2e appui revient à ta voix normale.',function(row){HK_FX.forEach(function(a){row(a[0],a[1])})}));
  panel.appendChild(hkFold('hold','Tant que j’appuie','La voix ou l’effet dure tant que la touche est enfoncée. Quand tu la lâches, tu retrouves ta voix d’avant.',function(row){HK_HOLD.forEach(function(a){row(a[0],a[1])})}));
  var names=[],mic='';
  hkData.tracks.forEach(function(t){if(names.indexOf(t.name)<0)names.push(t.name);if(t.mic)mic=t.name});
  var here=names.slice();
  hkData.items.forEach(function(x){if(x.action.indexOf('track:')===0){var n=x.action.slice(x.action.indexOf(':',6)+1);if(names.indexOf(n)<0)names.push(n)}});
  var total=0,tracks=names.map(function(name,i){
    var d=hkFold('t:'+name,name,here.indexOf(name)<0?'Cette piste n’est plus là.':'',function(row){
      HK_TRACK.forEach(function(op){var action='track:'+op[0]+':'+name;
        if(!hkBound(action)&&((op[0]==='live'&&!hkData.obs)||(op[0]==='vod'&&!hkData.vod)||((op[0]==='duck'||op[0]==='vod')&&name===mic)||(op[0]==='smute'&&name===mic)||here.indexOf(name)<0))return;
        row(action,op[1])})},true);
    total+=d.hkCount;return d});
  var all=hkFold('tracks','Pistes','Ouvre une piste. Les volumes avancent de 2 dB par appui, et continuent si tu gardes la touche.',function(row,rows){tracks.forEach(function(d){rows.push(d)})});
  if(total)all.firstChild.appendChild(h('span',{class:'hkcount',text:String(total),title:'Raccourcis choisis'}));
  panel.appendChild(all);
  panel.appendChild(hkFold('out','Sorties','Les volumes avancent de 2 dB par appui, et continuent si tu gardes la touche.',function(row){HK_OUT.forEach(function(a){if(a[0].indexOf('out:obs_')===0&&!hkData.obs&&!hkBound(a[0]))return;row(a[0],a[1])})}));
  var pads=hkData.pads.slice();hkData.items.forEach(function(x){if(x.action.indexOf('pad:')===0&&pads.indexOf(x.action.slice(4))<0)pads.push(x.action.slice(4))});
  panel.appendChild(hkFold('pads','Soundboard',pads.length?'Un appui joue le son, un second l’arrête.':'Ajoute des sons dans la page Soundboard pour leur donner une touche.',function(row){
    row('sounds','Arrêter les sons','Stoppe tous les sons du soundboard.');
    pads.forEach(function(name){row('pad:'+name,name,hkData.pads.indexOf(name)<0?'Ce son n’est plus dans le soundboard.':'')})}));
  var profs=hkData.profiles.slice();hkData.items.forEach(function(x){if(x.action.indexOf('profile:')===0&&profs.indexOf(x.action.slice(8))<0)profs.push(x.action.slice(8))});
  panel.appendChild(hkFold('profiles','Profils',profs.length?'Un appui charge le profil.':'Enregistre un profil dans Réglages › Profils pour lui donner une touche.',function(row){
    profs.forEach(function(name){row('profile:'+name,name,hkData.profiles.indexOf(name)<0?'Ce profil n’existe plus.':'')})}));
  panel.appendChild(hkFold('app','Application','',function(row){HK_APP.forEach(function(a){row(a[0],a[1],a[2])})}))}
function renderSettings(st){
  var r=st.routing;if(!r)return;
  hkSt=st;
  if(appCfg===null){if(st.app_mode)loadAppCfg();else appCfg=false}
  var key=JSON.stringify([r,appCfg===null?null:appCfg===false?false:cfgVer,setTab,quitAsk,hkVer,prof.ver,profDel]);if(key===setKey)return;setKey=key;
  var focusId=document.activeElement&&document.activeElement.closest&&document.activeElement.closest('#set-body')?document.activeElement.id:'';
  var obsSec=$('sec-obs');$('obs-home').appendChild(obsSec);   /* la fiche OBS vit hors du panneau pour survivre à sa reconstruction */
  var box=$('set-body');box.textContent='';
  var tabs=h('div',{class:'settabs',role:'tablist','aria-label':'Sections des réglages'});
  SET_TABS.forEach(function(t){var b=h('button',{class:'btn settab',type:'button',role:'tab','aria-selected':setTab===t[0]?'true':'false',id:'settab-'+t[0],text:t[1]});
    b.addEventListener('click',function(){hkStop();hkData=null;setTab=t[0];quitAsk=false;setKey='';renderSettings(st)});
    b.addEventListener('keydown',function(e){var ix=SET_TABS.map(function(x){return x[0]}).indexOf(t[0]);if(e.key==='ArrowRight'||e.key==='ArrowLeft'){var n=SET_TABS[(ix+(e.key==='ArrowRight'?1:SET_TABS.length-1))%SET_TABS.length][0];hkData=null;setTab=n;setKey='';renderSettings(st);$('settab-'+n).focus();e.preventDefault()}});
    tabs.appendChild(b)});
  box.appendChild(tabs);
  var panel=h('div',{class:'setpanel',role:'tabpanel','aria-labelledby':'settab-'+setTab});box.appendChild(panel);
  var live=appCfg&&typeof appCfg==='object';
  if(setTab==='audio'){
    var rs=h('button',{class:'btn pinkout',type:'button',id:'set-rs'},[icon(ICO_REFRESH,22),h('span',{text:'Redémarrer l’audio'})]);
    rs.addEventListener('click',function(){$('audio-btn').click()});
    var p=h('div',{class:'panel setp'},[sethead(GLYPH.headset,'Audio','pink')]);
    if(live){
      var d={micro:appCfg.micro,casque:appCfg.casque,stream:appCfg.stream,stream2:appCfg.stream2||'',stream3:appCfg.stream3||''};
      var save=h('button',{class:'btn primary',type:'button',id:'set-save',text:'Enregistrer et redémarrer'});save.disabled=true;
      function chg(k,v){d[k]=v;save.disabled=(d.micro===appCfg.micro&&d.casque===appCfg.casque&&d.stream===appCfg.stream&&d.stream2===(appCfg.stream2||'')&&d.stream3===(appCfg.stream3||''))}
      p.appendChild(h('div',{class:'flds'},[selectRow('Micro',appCfg.capture,appCfg.micro,function(v){chg('micro',v)},'set-micro'),selectRow('Sortie casque',appCfg.render,appCfg.casque,function(v){chg('casque',v)},'set-casque',{group:true}),selectRow('Sortie vocal (1er câble)',appCfg.render,appCfg.stream,function(v){chg('stream',v)},'set-stream',{group:true}),selectRow('Sortie live (2e câble, facultatif)',appCfg.render,appCfg.stream2||'',function(v){chg('stream2',v)},'set-stream2',{empty:'Aucune : le live et le vocal reçoivent la même chose',group:true}),selectRow('Sortie VOD sans musique (3e câble, facultatif)',appCfg.render,appCfg.stream3||'',function(v){chg('stream3',v)},'set-stream3',{empty:'Aucune : la VOD est identique au live',group:true})]));
      if(!findCable(appCfg.render))p.appendChild(cableHelp(false,function(){renderSettings(st)}));
      else if(!findCable(appCfg.render,[appCfg.stream,appCfg.casque]))p.appendChild(cableHelp(true,function(){renderSettings(st)}));
      if(r.obs_error)p.appendChild(h('p',{class:'hint warn',id:'set-obs-err',text:'La sortie live n’a pas pu être ouverte : '+r.obs_error+'. Soriq continue avec une seule sortie (le vocal).'}));
      if(r.vod_error)p.appendChild(h('p',{class:'hint warn',id:'set-vod-err',text:'La sortie VOD n’a pas pu être ouverte : '+r.vod_error+'. Le live et le vocal marchent normalement.'}));
      p.appendChild(h('dl',{class:'flds'},r.obs?[fld('Micro de Discord (entrée à choisir dans Discord)',r.obs_device||r.stream),fld('Lu par ton logiciel de stream',r.obs_other_end||r.obs)]:[fld('Lu par ton logiciel de stream',r.obs_device)]));
      save.addEventListener('click',function(){save.disabled=true;saveCfg(d).then(function(){toast('Choix enregistré dans soriq.ini : le moteur redémarre');askRestart(true);$('restart-yes').click()}).catch(function(e){save.disabled=false;toast('Refusé : '+e.message)})});
      p.appendChild(h('p',{class:'hint',text:'Le changement s’applique au redémarrage du moteur (quelques secondes). Pour séparer Discord et ton logiciel de stream, ajoute un 2e câble virtuel : le 1er en « Sortie vocal », le 2e en « Sortie live ».'}));
      p.appendChild(h('div',{class:'btnrow'},[save,rs]))}
    else{
      p.appendChild(h('dl',{class:'flds'},[fld('Micro',r.mic),fld('Sortie casque',r.head),fld('Sortie vocal',r.stream)].concat(r.obs?[fld('Sortie live',r.obs)]:[]).concat(r.vod?[fld('Sortie VOD',r.vod)]:[]).concat([fld('Lu par ton logiciel de stream',r.obs?r.obs_other_end:r.obs_device)])));
      p.appendChild(h('p',{class:'hint',text:'Moteur lancé en console : les choix se font avec --mic, --head et --stream. Avec l’installeur, ils se règlent ici.'}));p.appendChild(rs)}
    panel.appendChild(p);}
  else if(setTab==='profiles'){profPanel(panel,st)}
  else if(setTab==='keys'){hkPanels(panel)}
  else if(setTab==='obs'){
    if(r)panel.appendChild(obsSec);else panel.appendChild(h('p',{class:'hint',text:'Le moteur n’a pas encore indiqué sa sortie vers ton logiciel de stream.'}));
  }
  else if(setTab==='decks'){
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_LAYERS,'Decks','violet'),
      h('div',{class:'decks'},[deckRow('Ulanzi D200X','plugin Ulanzi Studio fourni',true),deckRow('Elgato','à venir',false),deckRow('Mirabox','à venir',false)])]))}
  else if(setTab==='start'){
    var p2=h('div',{class:'panel setp'},[sethead(ICO_REFRESH,'Démarrage','cyan')]);
    if(live){
      p2.appendChild(switchRow('Lancer Soriq avec Windows','Au démarrage de Windows, Soriq se range près de l’horloge, sans fenêtre.',!!appCfg.autostart,function(on,b){saveCfg({autostart:on?1:0}).catch(function(e){b.setAttribute('aria-checked',on?'false':'true');toast('Refusé : '+e.message)})},'set-autostart'));
      p2.appendChild(switchRow('Ouvrir la fenêtre au lancement','Sinon Soriq démarre discrètement dans la zone de notification.',!!appCfg.auto_open,function(on,b){saveCfg({auto_open:on?1:0}).catch(function(e){b.setAttribute('aria-checked',on?'false':'true');toast('Refusé : '+e.message)})},'set-autoopen'));
      var port=h('input',{type:'number',class:'setnum',id:'set-port',min:'1024',max:'65535',value:String(appCfg.port||''),'aria-label':'Port de la page Soriq'});
      var pbtn=h('button',{class:'btn',type:'button',id:'set-port-save',text:'Enregistrer'});
      pbtn.addEventListener('click',function(){saveCfg({port:port.value}).then(function(){toast('Port enregistré : il sera pris en compte au prochain redémarrage')}).catch(function(e){toast('Refusé : '+e.message)})});
      p2.appendChild(h('div',{class:'swrow'},[h('div',{},[h('b',{text:'Port de la page'}),h('small',{text:'Change-le seulement si un autre programme l’utilise (1024 à 65535).'})]),h('div',{class:'btnrow'},[port,pbtn])]))}
    else p2.appendChild(h('p',{class:'hint',text:'Ces options existent avec l’installeur. En console, rien à régler ici.'}));
    var q=h('div',{class:'quit'});
    if(live){
      if(!quitAsk){var qb=h('button',{class:'btn danger quitbtn',type:'button',id:'set-quit'},[icon(MUTE_ICON,22),h('span',{text:'Quitter Soriq'})]);qb.addEventListener('click',function(){quitAsk=true;setKey='';renderSettings(st);$('set-quit-no').focus()});q.appendChild(qb)}
      else{
        var yes=h('button',{class:'btn danger quitbtn',type:'button',id:'set-quit-yes',text:'Oui, quitter'}),no=h('button',{class:'btn',type:'button',id:'set-quit-no',text:'Annuler'});
        no.addEventListener('click',function(){quitAsk=false;setKey='';renderSettings(st);$('set-quit').focus()});
        yes.addEventListener('click',function(){yes.disabled=true;restarting=false;api('POST','/v1/engine/quit').then(function(){restarting=true;byeScreen()}).catch(function(e){yes.disabled=false;toast('Impossible de quitter : '+e.message)})});
        q.appendChild(h('p',{class:'hint',text:'Plus de son Soriq dans le casque, le vocal et le live tant que tu ne le relances pas. Quitter ?'}));q.appendChild(h('div',{class:'btnrow'},[yes,no]))}}
    p2.appendChild(q);panel.appendChild(p2)}
  else if(setTab==='look'){
    var z=lookGet('soriq-zoom','1'),sel=h('select',{class:'setsel',id:'set-zoom','aria-label':'Taille de la page'});
    [['0.9','90 %'],['1','100 %'],['1.1','110 %'],['1.25','125 %']].forEach(function(o){var op=h('option',{value:o[0],text:o[1]});if(o[0]===z)op.selected=true;sel.appendChild(op)});
    sel.addEventListener('change',function(){lookSet('soriq-zoom',sel.value);applyLook()});
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_LAYERS,'Apparence','violet'),
      h('div',{class:'swrow'},[h('div',{},[h('b',{text:'Taille de la page'}),h('small',{text:'Agrandis si tu es loin de l’écran, réduis pour voir plus de tranches.'})]),sel]),
      switchRow('Réduire les animations','Coupe les transitions : utile sur un PC chargé ou si le mouvement te gêne.',lookGet('soriq-calm','0')==='1',function(on){lookSet('soriq-calm',on?'1':'0');applyLook()},'set-calm'),
      h('p',{class:'hint',text:'Ces deux choix restent dans ce navigateur (la fenêtre Soriq).'})]))}
  else{
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_INFO,'À propos','cyan'),
      h('dl',{class:'flds'},[fld('Version',live?'Soriq '+appCfg.version:'—'),fld('Adresse de la page','127.0.0.1:'+(location.port||'80')),fld('Fichier de réglages',live?appCfg.ini_path:'—')]),
      h('p',{class:'hint',text:'Ton audio et tes réglages restent sur ton PC. Soriq se connecte à Internet pour deux choses : demander à GitHub s’il existe une nouvelle version, et la télécharger quand tu cliques sur « Installer la mise à jour ». Tu peux modifier le fichier de réglages à la main (icône de la zone de notification › Ouvrir le dossier).'})]));
    if(live){
      var nb=h('button',{class:'btn',type:'button',id:'set-news',text:'Voir les nouveautés'});nb.addEventListener('click',function(){openWhatsNew(appCfg.version,'',true)});
      var cb=h('button',{class:'btn',type:'button',id:'set-check',text:'Vérifier maintenant'}),msg=h('span',{class:'hint',id:'set-checkmsg',role:'status'});
      cb.disabled=appCfg.verif_maj===false;
      cb.addEventListener('click',function(){cb.disabled=true;msg.textContent='Recherche en cours…';checkUpdate(false).then(function(r){cb.disabled=false;msg.textContent=r==='none'?'Tu as la dernière version.':r==='error'?'Impossible de joindre GitHub.':'';if(r==='new')openUpdate()})});
      panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_INFO,'Mises à jour','cyan'),
        switchRow('Vérifier les nouvelles versions','Soriq demande à GitHub à l’ouverture. Ton audio et tes réglages ne sont pas envoyés.',appCfg.verif_maj!==false,function(on){
          saveCfg({verif_maj:on?1:0}).then(function(){if(!on){upd=null;$('upd-btn').hidden=true}setKey=''}).catch(function(){setKey=''})},'set-verif'),
        h('div',{class:'btnrow'},[nb,cb,msg])]))}
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_INFO,'Version bêta : un souci ?','pink'),h('p',{class:'hint',id:'set-beta',text:'Il n’y a pas de support officiel pour régler les problèmes, mais tu peux me contacter sur Discord : on cherchera une solution ensemble. Pour que je comprenne, clique sur « Copier le rapport » dans la page Santé et colle-le dans ton message. Ajoute le fichier soriq.log (icône près de l’horloge › Ouvrir le dossier) et dis ce que tu faisais : appli, jeu, logiciel de stream.'})]));
    var gb=[h('button',{class:'btn',type:'button',id:'set-tour',text:'Faire la visite guidée'})];gb[0].addEventListener('click',function(){startTour()});
    if(live){var wb=h('button',{class:'btn',type:'button',id:'set-wizard',text:'Relancer l’assistant'});wb.addEventListener('click',function(){openWizard()});gb.unshift(wb)}
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_INFO,'Assistant et visite guidée','violet'),h('p',{class:'hint',text:'L’assistant règle micro, casque et vocal. La visite montre les boutons du Mixeur et des autres pages.'}),h('div',{class:'btnrow'},gb)]))}
  if(focusId){var f=$(focusId);if(f&&f.focus)f.focus()}}
function byeScreen(){
  var o=h('div',{class:'bye',role:'alertdialog','aria-modal':'true','aria-labelledby':'bye-t'},[h('h2',{id:'bye-t',text:'Soriq est fermé'}),h('p',{text:'Le moteur est arrêté. Tu peux fermer cette fenêtre. Pour le relancer, ouvre Soriq depuis le menu Démarrer.'})]);
  document.body.appendChild(o)}

/* ---- pages (rail à gauche) et bascule de vue ---- */
var view='simple',page='mixeur';
var NSV='http'+':'+'//www.w3.org/2000/svg';
function icon(paths,sz){sz=sz||24;var svg=document.createElementNS(NSV,'svg');['viewBox:0 0 24 24','width:'+sz,'height:'+sz,'fill:none','stroke:currentColor','stroke-width:1.8','stroke-linecap:round','stroke-linejoin:round','focusable:false','aria-hidden:true'].forEach(function(kv){var i=kv.indexOf(':');svg.setAttribute(kv.slice(0,i),kv.slice(i+1))});paths.forEach(function(d){var q=document.createElementNS(NSV,'path');q.setAttribute('d',d);svg.appendChild(q)});return svg}
var STREAM_ICON=[circ(12,12,2),'M7.8 7.8a6 6 0 0 0 0 8.4','M16.2 7.8a6 6 0 0 1 0 8.4','M4.9 4.9a10 10 0 0 0 0 14.2','M19.1 4.9a10 10 0 0 1 0 14.2'];
var PAGES=[
  ['mixeur','Mixeur',['M6 4v16','M12 4v16','M18 4v16','M4 9h4','M10 15h4','M16 8h4']],
  ['voix','Voix',GLYPH.mic],
  ['soundboard','Soundboard',GLYPH.pads],
  ['sources','Sources',GLYPH.cable],
  ['sante','Santé',GLYPH.wave],
  ['reglages','Réglages',['M4 7h10','M18 7h2','M4 17h2','M10 17h10',circ(16,7,2),circ(8,17,2)]]];
var PAGE_NAME={};PAGES.forEach(function(p){PAGE_NAME[p[0]]=p[1]});
(function(){var rail=$('rail');PAGES.forEach(function(p){var b=h('button',{type:'button',class:'rb','data-page':p[0]});b.appendChild(icon(p[2]));b.appendChild(h('span',{text:p[1]}));b.addEventListener('click',function(){showPage(p[0],true)});rail.appendChild(b)})})();
function showPage(p,push){
  if(!PAGE_NAME[p])p='mixeur';page=p;
  if(p==='reglages'){hkData=null;setKey=''}else hkStop();
  $('view-simple').hidden=!(p==='mixeur'&&view==='simple');$('view-adv').hidden=!(p==='mixeur'&&view==='adv');
  PAGES.forEach(function(q){if(q[0]!=='mixeur')$('page-'+q[0]).hidden=p!==q[0]});
  Array.prototype.forEach.call(document.querySelectorAll('.rb'),function(b){if(b.getAttribute('data-page')===p)b.setAttribute('aria-current','page');else b.removeAttribute('aria-current')});
  document.title='Soriq · '+(p==='mixeur'?(view==='adv'?'Vue Avancée':'Vue Simple'):PAGE_NAME[p]);
  if(push&&location.hash!=='#'+p){try{history.replaceState(null,'','#'+p)}catch(e){}}
  tick()}
function setView(v,save){
  view=v==='adv'?'adv':'simple';
  $('tab-simple').setAttribute('aria-pressed',view==='simple'?'true':'false');$('tab-adv').setAttribute('aria-pressed',view==='adv'?'true':'false');
  if(save){try{localStorage.setItem('soriq-view',view)}catch(e){}}
  showPage('mixeur',true)}
$('tab-simple').addEventListener('click',function(){setView('simple',true)});
$('tab-adv').addEventListener('click',function(){setView('adv',true)});
window.addEventListener('hashchange',function(){var p=location.hash.replace('#','');if(p!==page)showPage(p,false)});
/* bloc Sorties repliable */
function setDock(shut,save){var d=$('dock');d.classList.toggle('shut',shut);var b=$('dock-toggle');b.setAttribute('aria-expanded',shut?'false':'true');b.setAttribute('aria-label',shut?'Déplier le bloc Sorties':'Replier le bloc Sorties');if(save){try{localStorage.setItem('soriq-dock',shut?'0':'1')}catch(e){}}}
$('dock-toggle').addEventListener('click',function(){setDock(!$('dock').classList.contains('shut'),true)});
/* menu « Moteur connecté ▾ » : redémarrer l'audio / le moteur */
function engineMenu(open){var m=$('engine-menu'),b=$('engine-btn');m.hidden=!open;b.setAttribute('aria-expanded',open?'true':'false')}
$('engine-btn').addEventListener('click',function(e){e.stopPropagation();engineMenu($('engine-menu').hidden)});
document.addEventListener('click',function(e){if(!$('engine-menu').hidden&&!$('engine-menu').contains(e.target))engineMenu(false)});
document.addEventListener('keydown',function(e){if(e.key==='Escape'&&!$('engine-menu').hidden){engineMenu(false);$('engine-btn').focus()}});

/* ---- redémarrage du moteur audio ---- */
function restartNote(msg,bad){var c=$('conn');connOk=null;c.textContent=msg;c.className='chip'+(bad?' bad':'')}
function restartWait(){
  var t0=Date.now(),wentDown=false;
  (function poll(){
    var el=Date.now()-t0;
    if(el>60000){restarting=false;restartNote('Le moteur ne revient pas : relance soriq_engine.exe à la main',true);return}
    fetch('/',{cache:'no-store',credentials:'omit'}).then(function(r){
      if(r.ok&&(wentDown||el>10000)){location.reload();return}
      setTimeout(poll,500)
    }).catch(function(){wentDown=true;setTimeout(poll,500)})})()}
var audioRestarting=false,audioNoteTimer=0;
function audioNote(msg){var n=$('audio-note');clearTimeout(audioNoteTimer);if(!msg){n.hidden=true;n.textContent='';return}n.hidden=false;n.textContent=msg}
function audioFull(msg){audioRestarting=false;restarting=true;$('audio-btn').disabled=true;$('restart-btn').disabled=true;audioNote('');restartNote(msg);restartWait()}
function audioPoll(t0){
  setTimeout(function(){
    var el=Date.now()-t0;
    if(el>25000){audioRestarting=false;$('audio-btn').disabled=false;audioNote('Le redémarrage de l\'audio prend trop de temps : essaie « Redémarrer le moteur ».');return}
    fetch('/v1/audio/restart',{headers:{'X-Soriq-Token':TOKEN},cache:'no-store',credentials:'omit'}).then(function(r){return r.json().then(function(j){return {ok:r.ok,j:j}})}).then(function(x){
      var st=x.ok?x.j.state:'';
      if(st==='running'){audioPoll(t0);return}
      if(st==='failed'){audioFull('Windows a refusé de rouvrir l\'audio : le moteur se relance entièrement…');return}
      audioRestarting=false;$('audio-btn').disabled=false;
      if(st==='done'){audioNote('Audio redémarré en '+(x.j.last_ms/1000).toFixed(1).replace('.',',')+' s');audioNoteTimer=setTimeout(function(){audioNote('')},6000)}
      else audioNote('Redémarrage de l\'audio : réponse inattendue du moteur')
    }).catch(function(){audioFull('Le moteur ne répond plus : redémarrage complet en cours…')})
  },250)}
$('audio-btn').addEventListener('click',function(){
  if(audioRestarting||restarting)return;
  audioRestarting=true;$('audio-btn').disabled=true;audioNote('Redémarrage de l\'audio…');
  api('POST','/v1/audio/restart').then(function(){audioPoll(Date.now())}).catch(function(e){audioRestarting=false;$('audio-btn').disabled=false;audioNote('');toast('Redémarrage de l\'audio impossible : '+e.message)})});
function askRestart(on){$('restart-btn').hidden=on;$('restart-ask').hidden=!on;if(on)$('restart-no').focus();else $('restart-btn').focus()}
$('restart-btn').addEventListener('click',function(){askRestart(true)});
$('restart-no').addEventListener('click',function(){askRestart(false)});
$('restart-yes').addEventListener('click',function(){
  restarting=false;api('POST','/v1/engine/restart').then(function(){
    restarting=true;askRestart(false);engineMenu(false);$('restart-btn').disabled=true;restartNote('Redémarrage du moteur…');restartWait()
  }).catch(function(e){askRestart(false);toast('Redémarrage impossible : '+e.message)})});

/* ---- assistant de premier lancement (micro, casque, stream) et visite guidée ---- */
var wiz=null,tour=null,assistantAsked=false;
function sessGet(k){try{return sessionStorage.getItem(k)}catch(e){return null}}
function sessSet(k,v){try{sessionStorage.setItem(k,v)}catch(e){}}
function trapKeys(panel,onEsc){
  return function(e){
    if(e.key==='Escape'){e.preventDefault();e.stopPropagation();onEsc();return}
    if(e.key!=='Tab')return;
    var f=[].slice.call(panel.querySelectorAll('button:not([disabled]),select:not([disabled]),a[href]'));if(!f.length){e.preventDefault();return}
    var first=f[0],last=f[f.length-1];
    if(!panel.contains(document.activeElement)){e.preventDefault();first.focus()}
    else if(e.shiftKey&&document.activeElement===first){e.preventDefault();last.focus()}
    else if(!e.shiftKey&&document.activeElement===last){e.preventDefault();first.focus()}}}
/* ---- v0.66 : « Quoi de neuf » après une mise à jour, et alerte quand une nouvelle version sort sur GitHub ---- */
var NOTES=[{"v": "0.71", "items": [{"type": "better", "title": "Mise à jour plus claire", "text": "Un écran montre les étapes, la fenêtre se ferme puis se rouvre toute seule et te confirme que c’est installé."}, {"type": "fix", "title": "La bonne fenêtre au premier plan", "text": "Avec une page web parlant de Soriq ouverte, Soriq pouvait la mettre devant à la place de sa propre fenêtre."}]}, {"v": "0.70", "items": [{"type": "new", "title": "Mise à jour en un clic", "text": "Quand une nouvelle version sort, Soriq peut la télécharger, l’installer et redémarrer avec tes réglages, après ton accord."}, {"type": "new", "title": "La musique baisse quand tu parles", "text": "C’est le ducking. Allume-le dans le bloc Sorties, choisis les pistes concernées, règle la force de la baisse."}, {"type": "new", "title": "Profils", "text": "Un jeu de réglages par type de live, à charger d’un clic ou avec une touche. Dans Réglages, Profils."}, {"type": "new", "title": "Exporter et partager", "text": "Un profil ou tes réglages actuels tiennent dans un fichier que tu peux envoyer ou garder en sauvegarde."}, {"type": "new", "title": "Effet de voix sur touche maintenue", "text": "Voix, réverb ou écho tant que tu gardes la touche. Dans Réglages, Raccourcis."}, {"type": "new", "title": "VOD sans musique", "text": "Une 3e sortie, avec un câble virtuel de plus, pour une rediffusion sans la musique."}, {"type": "new", "title": "Pourquoi on ne m’entend pas ?", "text": "Un bouton écoute ton micro 4 secondes, cherche la panne et te propose la réparation."}]}, {"v": "0.69", "items": [{"type": "new", "title": "Raccourcis clavier globaux", "text": "Une touche suffit, même quand ton jeu est au premier plan : parler ou couper tant qu’elle est enfoncée, voix et effets, chaque piste, volume des sorties, soundboard. À choisir dans Réglages, onglet Raccourcis."}, {"type": "new", "title": "Popups de périphériques", "text": "Un message aux couleurs de Soriq en bas à droite de l’écran quand un périphérique se débranche, revient ou apparaît. Masqué de la capture d’écran."}, {"type": "new", "title": "Reconnexion automatique", "text": "Micro ou casque débranché en plein live ? Rebranche-le, Soriq le reprend tout seul. Le reste continue de tourner pendant ce temps. Soriq démarre aussi quand il n’est pas encore branché."}, {"type": "new", "title": "Alerte de périphérique débranché", "text": "Un bandeau t’indique quel périphérique manque, sur toutes les pages."}]}, {"v": "0.66", "items": [{"type": "new", "title": "Fenêtre des nouveautés", "text": "Après chaque mise à jour, Soriq te montre ce qui a changé. Tu la retrouves dans Réglages, À propos."}, {"type": "new", "title": "Alerte de nouvelle version", "text": "Quand une version sort, Soriq te prévient à l’ouverture et te donne le lien. Tu peux couper cette vérification dans Réglages, À propos."}]}, {"v": "0.65", "items": [{"type": "new", "title": "Soriq parle anglais", "text": "L’application, l’installeur et le menu près de l’horloge existent en anglais. L’interrupteur en haut à droite change la langue."}]}];   /* rempli par tools/embed_ui.py à partir de app/notes.json */
var RELEASES_URL='https:'+'//github.com/Mickog91/soriq/releases';
var LATEST_API='https:'+'//api.github.com/repos/Mickog91/soriq/releases/latest';
var news=null,upd=null;
function verNum(v){var m=/^(\d{1,4})\.(\d{1,4})(?:\.(\d{1,4}))?$/.exec(String(v||''));return m?Number(m[1])*1e8+Number(m[2])*1e4+Number(m[3]||0):0}
/* le texte de la release GitHub : sous « ## Nouveautés » (ou « ## What’s new »), des lignes « - **Nouveau · Titre** : explication » */
function parseNotes(body){
  var want=(EN?'What’s new':'Nouveautés').replace(/’/g,"'"),on=false,out=[];
  String(body||'').split(/\r?\n/).forEach(function(line){
    if(/^##\s/.test(line)){on=line.replace(/^##\s+/,'').replace(/’/g,"'").trim()===want;return}
    var m=on&&/^\s*[-*]\s+(.+)$/.exec(line);if(!m||out.length>=20)return;
    var k=/^\*\*([^·*]+)·([^*]+)\*\*\s*:?\s*(.*)$/.exec(m[1]);
    if(!k){out.push({type:'better',title:m[1].replace(/\*\*/g,'').slice(0,200),text:''});return}
    var tag=k[1].trim().toLowerCase();
    out.push({type:/^(nouveau|new)/.test(tag)?'new':/^(corr|fix)/.test(tag)?'fix':'better',title:k[2].trim().slice(0,200),text:k[3].trim().slice(0,600)})});
  return out}
function newsTag(t){return h('span',{class:'newstag '+t,text:t==='new'?'Nouveau':t==='fix'?'Correctif':'Amélioration'})}
function closeNews(){if(!news||news.locked)return;var n=news;news=null;document.removeEventListener('keydown',n.keys,true);n.root.remove();if(n.back&&n.back.focus&&document.contains(n.back))n.back.focus();if(n.onClose)n.onClose()}
function openNews(o){
  if(news||wiz||tour)return false;
  var list=h('div',{class:'newslist',tabindex:'0','aria-label':'Liste des changements'});
  o.groups.forEach(function(g){
    if(g.head)list.appendChild(h('h3',{class:'newsver',text:g.head}));
    g.items.forEach(function(it){list.appendChild(h('div',{class:'newsitem'},[newsTag(it.type),h('div',{},[h('b',{text:it.title}),it.text?h('span',{class:'txt',text:it.text}):null])]))})});
  var foot=h('div',{class:'newsfoot'});
  if(o.link&&o.install)updateFoot(foot,o,'offer');
  else if(o.link){
    var later=h('button',{class:'btn',type:'button',id:'news-later',text:'Plus tard'});later.addEventListener('click',closeNews);foot.appendChild(later);
    var dl=h('a',{class:'btn news-main',id:'news-dl',href:o.link,target:'_blank',rel:'noopener noreferrer',text:'Télécharger la mise à jour'});dl.addEventListener('click',function(){setTimeout(closeNews,0)});foot.appendChild(dl)}
  else{var ok=h('button',{class:'btn news-main',type:'button',id:'news-ok',text:'Compris'});ok.addEventListener('click',closeNews);foot.appendChild(ok)}
  var panel=h('div',{class:'newspanel',role:'dialog','aria-modal':'true','aria-labelledby':'news-title'},[
    h('div',{class:'newshead'+(o.done?' done':'')},[o.done?h('span',{class:'donemark','aria-hidden':'true',text:'✓'}):null,h('p',{class:'kicker',text:o.kicker}),h('h2',{id:'news-title',text:o.title}),h('p',{text:o.sub})]),list,foot]);
  var root=h('div',{class:'newswrap'},[panel]);
  news={root:root,back:document.activeElement,onClose:o.onClose,keys:trapKeys(panel,closeNews)};
  document.body.appendChild(root);
  document.addEventListener('keydown',news.keys,true);
  (foot.querySelector('.news-main')||foot.firstChild).focus();
  return true}
/* mise à jour depuis l'application : proposer, confirmer (le son est coupé), télécharger, installer, puis recharger la page */
function updateFoot(foot,o,step,text){
  foot.textContent='';
  var msg=null;
  function say(t){msg=h('p',{class:'upmsg',id:'up-msg',role:'status',tabindex:'-1',text:t});foot.appendChild(msg)}
  function btn(id,label,main,fn){var b=h('button',{class:'btn'+(main?' news-main':''),type:'button',id:id,text:label});b.addEventListener('click',fn);foot.appendChild(b);return b}
  function link(label){var a=h('a',{class:'btn',id:'news-dl',href:o.link,target:'_blank',rel:'noopener noreferrer',text:label});a.addEventListener('click',function(){setTimeout(closeNews,0)});foot.appendChild(a)}
  if(step==='offer'){btn('news-later','Plus tard',false,closeNews);link('Page de téléchargement');
    btn('up-go','Installer la mise à jour',true,function(){updateFoot(foot,o,'confirm');$('up-no').focus()})}
  else if(step==='confirm'){say('Le son de Soriq sera coupé pendant l’installation. La fenêtre se ferme puis se rouvre toute seule. En plein live, attends la fin.');
    btn('up-no','Annuler',false,function(){updateFoot(foot,o,'offer');$('up-go').focus()});
    btn('up-yes','Oui, installer',true,function(){runUpdate(foot,o)})}
  else if(step==='failed'){say(text);btn('news-later','Fermer',false,closeNews);link('Page de téléchargement');
    btn('up-retry','Réessayer',true,function(){runUpdate(foot,o)}).focus()}
  else{say(text);btn('news-later','Fermer',false,closeNews).focus()}}
/* écran plein pendant la mise à jour : les trois étapes, toujours en mouvement, pour qu'on ne croie pas que c'est figé */
function updateScreen(version){
  var steps=['Téléchargement','Installation','Redémarrage'].map(function(t){var st=h('span',{class:'upst'});return {li:h('li',{},[h('i',{'aria-hidden':'true'}),h('span',{text:t}),st]),st:st}});
  var bar=h('progress',{class:'upbar',id:'up-bar',max:'100','aria-label':'Avancement de la mise à jour'});
  var msg=h('p',{class:'upmsg',id:'up-msg',role:'status'});
  var wait=h('div',{class:'upwait','aria-hidden':'true'},[h('i'),h('i'),h('i'),h('i'),h('i')]);
  var box=h('div',{class:'upbox',tabindex:'-1',role:'dialog','aria-modal':'true','aria-labelledby':'up-title'},[wait,
    h('h2',{id:'up-title',text:'Mise à jour de Soriq '+version}),h('ol',{class:'upsteps'},steps.map(function(x){return x.li})),bar,msg,
    h('p',{class:'uphint',text:'La fenêtre va se fermer puis se rouvrir toute seule. Tu n’as rien à faire.'})]);
  var root=h('div',{class:'upscreen',id:'up-screen'},[box]);document.body.appendChild(root);box.focus();
  return {root:root,bar:bar,
    step:function(n,text){steps.forEach(function(x,i){x.li.className=i<n?'done':i===n?'now':'';x.st.textContent=i<n?'terminé':i===n?'en cours':''});msg.textContent=text},
    close:function(){root.remove()}}}
function reloadUpdated(){var q=location.search.replace(/[?&](maj|tray)=1/g,'').replace(/^&/,'?');location.replace(location.pathname+(q?q+'&':'?')+'maj=1')}
function runUpdate(foot,o){
  if(!news)return;
  news.locked=true;foot.textContent='';   /* aucun bouton ne reste atteignable derrière l’écran de mise à jour */
  var sc=updateScreen(o.version),last=0,misses=0;
  sc.step(0,'Soriq télécharge la nouvelle version…');sc.bar.value=0;
  function fail(t){sc.close();if(!news)return;news.locked=false;updateFoot(foot,o,'failed',t)}
  function install(){sc.step(1,'Installation… le son de Soriq est coupé quelques instants.');sc.bar.removeAttribute('value');restarting=true;restartNote('Mise à jour en cours…');updateWait(sc,fail,foot,o)}
  function poll(){api('GET','/v1/app/update').then(function(s){
    misses=0;
    if(s.state==='download'){last=s.percent;sc.bar.value=s.percent;sc.step(0,'Téléchargement… '+s.percent+' %');setTimeout(poll,400)}
    else if(s.state==='install')install();
    else fail(s.message||'La mise à jour n’a pas abouti.')
  }).catch(function(){
    if(++misses<6){setTimeout(poll,500);return}
    if(last===100)install();else fail('Le moteur ne répond plus. Relance Soriq, puis réessaie.')})}
  api('POST','/v1/app/update',{v:o.version}).then(poll).catch(function(e){fail(e.message)})}
/* Soriq s'arrête, l'installeur passe, le nouveau Soriq ferme cette fenêtre et en ouvre une neuve. S'il ne la ferme pas
   (page ouverte dans un navigateur ordinaire), elle se recharge d'elle-même au bout de quelques secondes. */
function updateWait(sc,fail,foot,o){
  var t0=Date.now(),back=0;
  (function poll(){
    if(Date.now()-t0>90000){restarting=false;sc.close();if(news){news.locked=false;updateFoot(foot,o,'lost','Soriq ne revient pas. Relance-le depuis le raccourci du bureau ou le menu Démarrer.')}return}
    fetch('/v1/app/update',{headers:{'X-Soriq-Token':TOKEN},cache:'no-store',credentials:'omit'}).then(function(r){
      if(r.status===401){   /* nouveau jeton : le Soriq mis à jour a pris la place */
        if(!back){back=Date.now();sc.step(2,'Soriq redémarre…')}
        if(Date.now()-back>8000)reloadUpdated();else setTimeout(poll,500);return}
      return r.json().then(function(s){
        if(s.state==='failed'){restarting=false;fail(s.message)}
        else if(s.state==='idle')reloadUpdated();
        else setTimeout(poll,500)})
    }).catch(function(){sc.step(2,'Soriq redémarre…');setTimeout(poll,500)})})()}
/* les nouveautés de la version installée. since vide : seulement la version actuelle ; all : tout l’historique (bouton des Réglages) */
function openWhatsNew(cur,since,all,onClose){
  var vs=NOTES.filter(function(n){return verNum(n.v)<=verNum(cur)&&(all||(since?verNum(n.v)>verNum(since):n.v===cur))});
  if(!vs.length)return false;
  return openNews({kicker:'Quoi de neuf',title:'Soriq '+cur,sub:all?'Les changements, version par version.':'Soriq vient d’être mis à jour. Voici les changements.',
    groups:vs.map(function(n){return {head:vs.length>1?'Version '+n.v:'',items:n.items}}),onClose:onClose})}
/* première fenêtre après « Installer la mise à jour » : dire clairement que c'est fait */
function openUpdated(cur,seen){
  var vs=NOTES.filter(function(n){return verNum(n.v)<=verNum(cur)&&(verNum(seen)&&verNum(seen)<verNum(cur)?verNum(n.v)>verNum(seen):n.v===cur)});
  try{history.replaceState(null,'',location.pathname+location.search.replace(/[?&]maj=1/,'')+location.hash)}catch(e){}   /* F5 ne le redit pas */
  return openNews({kicker:'Mise à jour terminée',done:true,title:'Soriq '+cur+' est installé',sub:'Tout s’est bien passé, tes réglages sont conservés.',
    groups:vs.map(function(n){return {head:vs.length>1?'Version '+n.v:'',items:n.items}}),
    onClose:function(){saveCfg({notes_vues:cur,maj_vue:cur}).then(function(){setKey=''}).catch(function(){})}})}
function openUpdate(){
  if(!upd||!appCfg)return;
  openNews({kicker:'Nouvelle version',title:'Soriq '+upd.v+' est disponible',sub:'Tu as la version '+appCfg.version+'. L’installeur garde tes réglages.',
    link:RELEASES_URL+'/tag/v'+upd.v,install:appCfg.maj_auto===true,version:upd.v,
    groups:[{head:'',items:upd.items.length?upd.items:[{type:'better',title:'Détails sur la page de téléchargement',text:''}]}],
    onClose:function(){saveCfg({maj_vue:upd.v}).then(function(){setKey=''}).catch(function(){})}})}
/* demande à GitHub la dernière version publiée. auto : ouvre la fenêtre si cette version n’a pas encore été montrée */
function checkUpdate(auto){
  if(!appCfg||appCfg.verif_maj===false)return Promise.resolve('off');
  return fetch(LATEST_API,{cache:'no-store',credentials:'omit',referrerPolicy:'no-referrer'}).then(function(r){if(!r.ok)throw new Error('HTTP '+r.status);return r.json()}).then(function(j){
    if(!appCfg||appCfg.verif_maj===false)return 'off';
    var v=String(j.tag_name||'').replace(/^v/,'');
    if(!(verNum(v)>verNum(appCfg.version))){upd=null;$('upd-btn').hidden=true;return 'none'}
    upd={v:v,items:parseNotes(j.body)};
    var b=$('upd-btn');b.hidden=false;b.textContent='Mise à jour '+v;
    if(auto&&appCfg.maj_vue!==v)openUpdate();
    return 'new'}).catch(function(){return 'error'})}   /* pas d’Internet ou GitHub injoignable : on ne dit rien */
function newsAtStart(c){
  var cur=c.version,seen=c.notes_vues||'';
  if(!verNum(cur))return;
  setInterval(function(){checkUpdate(false)},6*3600*1000);   /* en cours de live : seulement le bouton en haut, jamais de fenêtre */
  if(/[?&]maj=1/.test(location.search)&&openUpdated(cur,seen))return;
  if(verNum(seen)<verNum(cur)){
    var done=function(){saveCfg({notes_vues:cur}).catch(function(){}).then(function(){checkUpdate(true)})};
    if(openWhatsNew(cur,seen,false,done))return;
    done();return}
  checkUpdate(true)}
$('upd-btn').addEventListener('click',openUpdate);
function maybeAssistant(st){
  if(assistantAsked||!st.app_mode||wiz||tour)return;
  assistantAsked=true;
  api('GET','/v1/app/config').then(function(c){appCfg=c;cfgVer++;setKey='';
    if(c.assistant_fait===false){if(verNum(c.version))saveCfg({notes_vues:c.version}).catch(function(){});openWizard()}   /* nouvelle installation : rien à annoncer */
    else if(sessGet('soriq-tour')==='1'){sessSet('soriq-tour','0');startTour()}
    else newsAtStart(c)}).catch(function(){})}
function closeWiz(){if(!wiz)return;document.removeEventListener('keydown',wiz.keys,true);wiz.root.remove();wiz=null}
var WIZ_N=6;
var CABLE_URL='https:'+'//vb-audio.com/Cable/';   /* simple lien que la personne ouvre : aucune ressource n'est chargée par la page */
var isCableName=function(n){return /(cable|câble)([- ]?[a-d])? input|virtual cable/i.test(n||'')};
function findCable(list,skip){var r='';(list||[]).forEach(function(n){if(!r&&isCableName(n)&&(!skip||skip.indexOf(n)<0))r=n});return r}
function outName(n){return String(n||'').replace(/\binput\b/i,'Output').replace(/\s*\(.*\)\s*$/,'')}
/* encart « pas de câble virtuel » : lien de téléchargement + relecture de la liste Windows */
function cableHelp(second,onRefresh){
  var a=h('a',{class:'btn pinkout',href:CABLE_URL,target:'_blank',rel:'noopener noreferrer',id:'cable-dl',text:'Télécharger un câble virtuel (gratuit)'});
  var rf=h('button',{class:'btn',type:'button',id:'cable-refresh',text:'Actualiser la liste'});
  rf.addEventListener('click',function(){rf.disabled=true;api('GET','/v1/app/config').then(function(c){appCfg=c;cfgVer++;setKey=''}).catch(function(){}).then(function(){rf.disabled=false;onRefresh()})});
  return h('div',{class:'cablehelp',role:'status'},[
    h('b',{text:second?'Un 2e câble virtuel est nécessaire':'Aucun câble virtuel détecté'}),
    h('p',{text:second?'Pour régler ton logiciel de stream à part, il faut un 2e câble. Il s’installe comme le premier (le pack à 2 câbles est sur la même page).':'Un câble virtuel envoie Soriq vers Discord et ton logiciel de stream, sans passer par ton casque. Il est gratuit et s’installe en une minute.'}),
    h('p',{class:'hint',text:'Une fois installé, redémarre Windows, puis clique sur « Actualiser la liste ».'}),
    h('div',{class:'btnrow'},[a,rf])])}
function openWizard(){
  if(wiz||tour||!appCfg||typeof appCfg!=='object')return;
  var d={micro:appCfg.micro,casque:appCfg.casque,stream:appCfg.stream,stream2:appCfg.stream2||''},step=0,touched={stream:false};
  var isCable=isCableName;
  var panel=h('div',{class:'pickpanel wizpanel',role:'dialog','aria-modal':'true','aria-labelledby':'wiz-title'}),root=h('div',{class:'pickwrap wizwrap'},[panel]);
  document.body.appendChild(root);
  var meterFill=null,meterTxt=null;
  function changed(){return d.micro!==appCfg.micro||d.casque!==appCfg.casque||d.stream!==appCfg.stream||d.stream2!==(appCfg.stream2||'')}
  function finish(withTour,btn){
    if(btn)btn.disabled=true;
    var q={assistant_fait:1};if(changed()){q.micro=d.micro;q.casque=d.casque;q.stream=d.stream;q.stream2=d.stream2}
    saveCfg(q).then(function(){
      if(withTour)sessSet('soriq-tour','1');
      closeWiz();
      if(changed()){toast('Choix enregistré : le moteur redémarre');askRestart(true);$('restart-yes').click()}
      else if(withTour)startTour()
    }).catch(function(e){if(btn)btn.disabled=false;var m=panel.querySelector('.wizerr');if(m)m.textContent='Impossible d’enregistrer : '+e.message})}
  function skip(){saveCfg({assistant_fait:1}).catch(function(){});closeWiz()}
  function pickRow(label,list,cur,key,id,opt){
    return selectRow(label,list,cur,function(v){d[key]=v;if(key==='stream')touched.stream=true;draw(true)},id,opt||{group:key!=='micro'})}
  function card(ic,t,x){return h('div',{class:'wizcard'},[icon(ic,34),h('b',{text:t}),h('small',{text:x})])}
  function draw(keepFocus){
    var fid=keepFocus&&document.activeElement?document.activeElement.id:'';
    panel.textContent='';meterFill=null;meterTxt=null;
    var cableName=findCable(appCfg.render);
    var title,body=[];
    if(step===0){title='Bienvenue dans Soriq';
      body.push(h('p',{class:'wiztxt',text:'Soriq mélange tous tes sons et les envoie où il faut, séparément.'}));
      body.push(h('div',{class:'wizcards'},[card(GLYPH.mic,'Ton micro','ce que tu dis'),card(GLYPH.headset,'Ton casque','ce que tu entends'),card(STREAM_ICON,'Ton vocal','ce que Discord et ton live entendent')]));
      body.push(h('p',{class:'hint',text:'Quelques choix rapides, puis une visite d’une minute. Tout se change ensuite dans Réglages.'}))}
    else if(step===1){title='Ton micro';
      body.push(h('p',{class:'wiztxt',text:'Quel micro utilises-tu ?'}));
      body.push(pickRow('Micro',appCfg.capture,d.micro,'micro','wiz-micro',{}));
      var same=d.micro===appCfg.micro;
      meterFill=h('i');meterTxt=h('span',{class:'wizsub',text:same?'Parle : la barre doit bouger.':'Ce micro sera écouté après l’enregistrement : la barre bouge dans le Mixeur.'});
      body.push(h('div',{class:'wizmeter'},[h('div',{class:'hm','aria-hidden':'true'},[meterFill]),meterTxt]));
      if(same)body.push(h('p',{class:'hint',text:'La barre reste immobile ? Essaie un autre micro.'}))}
    else if(step===2){title='Ton casque';
      body.push(h('p',{class:'wiztxt',text:'Où t’écoutes-tu ? Ton casque ou tes enceintes.'}));
      body.push(pickRow('Sortie casque',appCfg.render,d.casque,'casque','wiz-casque'));
      if(isCable(d.casque))body.push(h('p',{class:'wizwarn',role:'status',text:'« '+d.casque+' » est un câble virtuel : tu n’entendrais rien. Prends ton casque ou tes enceintes.'}));
      else body.push(h('p',{class:'hint',text:'La bonne ligne est souvent déjà choisie.'}))}
    else if(step===3){title='Ton vocal';
      if(!touched.stream&&cableName&&d.stream===d.casque){d.stream=cableName;touched.stream=true}
      body.push(h('p',{class:'wiztxt',text:'Discord et ton logiciel de stream lisent cette sortie : un câble virtuel, pour qu’ils n’entendent pas ton casque.'}));
      body.push(pickRow('Sortie vocal',appCfg.render,d.stream,'stream','wiz-stream'));
      if(!cableName)body.push(cableHelp(false,function(){draw()}));
      if(d.stream===d.casque)body.push(h('p',{class:'wizwarn',role:'status',text:'Casque et vocal sont sur la même sortie : Discord et ton logiciel de stream entendraient ton casque. Prends un câble virtuel.'}));
      else if(isCable(d.stream))body.push(h('p',{class:'wizok',role:'status',text:'Parfait. Dans Discord, choisis « '+outName(d.stream)+' » comme micro. Dans ton logiciel de stream, ajoute une capture d’entrée audio sur « '+outName(d.stream)+' ».'}));
      else if(cableName)body.push(h('p',{class:'hint',text:'Le plus simple : un câble virtuel (« '+outName(cableName)+' » côté Discord et côté logiciel de stream).'}))}
    else if(step===4){title='Ton live (facultatif)';
      if(d.stream2===d.casque||d.stream2===d.stream)d.stream2='';
      var avail=appCfg.render.filter(function(n){return n!==d.casque&&n!==d.stream});
      body.push(h('p',{class:'wiztxt',text:'Ton logiciel de stream peut lire une sortie à part : tu règles ton stream sans toucher à Discord. Sans ça, les deux reçoivent la même chose.'}));
      body.push(pickRow('Sortie live',avail,d.stream2,'stream2','wiz-stream2',{group:true,empty:'Pas de sortie séparée'}));
      if(!findCable(avail))body.push(cableHelp(!!cableName,function(){draw()}));
      else if(d.stream2)body.push(h('p',{class:'wizok',role:'status',text:'Dans ton logiciel de stream, ajoute une capture d’entrée audio sur « '+outName(d.stream2)+' ».'}));
      else body.push(h('p',{class:'hint',text:'Tu peux passer cette étape et l’ajouter plus tard dans Réglages.'}))}
    else{title='Tout est prêt';
      body.push(h('dl',{class:'flds wizsum'},[fld('Micro',d.micro),fld('Casque',d.casque),fld('Vocal',d.stream),fld('Live',d.stream2||'Pas de sortie séparée')]));
      body.push(h('p',{class:'wiztxt',text:changed()?'Soriq va redémarrer son moteur (quelques secondes) pour appliquer ces choix.':'Rien à changer : ces choix sont déjà ceux de Soriq.'}));
      body.push(h('p',{class:'hint',id:'wiz-obs-tip',text:'Dans ton logiciel de stream, coupe la capture automatique du son du bureau et du micro (sur OBS : Paramètres → Audio, « Audio du bureau » et « Micro/Auxiliaire » sur Désactivé) : sinon tu t’entends en double, et ton micro passe sans les effets.'}));
      body.push(h('p',{class:'wizerr',role:'alert'}))}
    var foot=h('div',{class:'pickfoot wizfoot'});
    var sk=h('button',{class:'btn',type:'button',id:'wiz-skip',text:'Passer l’assistant'});sk.addEventListener('click',skip);foot.appendChild(sk);
    if(step>0){var bk=h('button',{class:'btn',type:'button',id:'wiz-back',text:'Retour'});bk.addEventListener('click',function(){step--;draw()});foot.appendChild(bk)}
    if(step<WIZ_N-1){var nx=h('button',{class:'btn primary',type:'button',id:'wiz-next',text:step===0?'C’est parti':'Suivant'});nx.addEventListener('click',function(){step++;draw()});foot.appendChild(nx)}
    else{
      var nt=h('button',{class:'btn',type:'button',id:'wiz-done',text:'Enregistrer sans visite'});nt.addEventListener('click',function(){finish(false,nt)});
      var yt=h('button',{class:'btn primary',type:'button',id:'wiz-tour',text:'Enregistrer et lancer la visite'});yt.addEventListener('click',function(){finish(true,yt)});
      foot.appendChild(nt);foot.appendChild(yt)}
    panel.appendChild(h('p',{class:'wizstep',text:'Étape '+(step+1)+' sur '+WIZ_N}));
    panel.appendChild(h('h2',{id:'wiz-title',text:title}));body.forEach(function(b){panel.appendChild(b)});panel.appendChild(foot);
    var f=fid&&document.getElementById(fid);
    if(f&&f.focus)f.focus();else{var t=panel.querySelector('select')||panel.querySelector('.btn.primary');if(t)t.focus()}}
  wiz={root:root,keys:trapKeys(panel,skip),update:function(st){
    if(!meterFill)return;var s=st.sources&&st.sources[0];if(!s||d.micro!==appCfg.micro)return;
    var db=srcDb(s),f=Math.max(0,Math.min(1,(db+60)/60));meterFill.style.width=((1-f)*100).toFixed(0)+'%'}};
  document.addEventListener('keydown',wiz.keys,true);
  draw()}

var TOURCFG=null;
function tourSteps(){
  var first=function(q){return function(){var c=$('sources').querySelector('.card');return c&&(q?c.querySelector(q):c)}};
  var fcol=function(lab){return function(){var c=$('sources').querySelector('.card');if(!c)return null;var ls=c.querySelectorAll('.lab');for(var i=0;i<ls.length;i++)if(ls[i].textContent===lab)return ls[i].parentNode;return null}};
  var rail=function(p){return function(){return document.querySelector('.rb[data-page="'+p+'"]')}};
  var vis=function(e){if(!e||!e.getBoundingClientRect)return null;var r=e.getBoundingClientRect();return r.width>2&&r.height>2?e:null};
  return [
    {page:'mixeur',el:first(),t:'Une carte par source',x:'Une carte par son : micro, Spotify, jeu, Discord… Tes pistes sont gardées : au prochain lancement, tout est là.'},
    {page:'mixeur',el:fcol('Casque'),t:'Casque',x:'Le volume de cette source dans ton casque. Rien d’autre ne bouge.'},
    {page:'mixeur',el:fcol('Vocal'),t:'Vocal',x:'Ce qui part vers Discord et ton live. Indépendant du casque : baisse la musique pour toi sans la baisser pour eux.'},
    {page:'mixeur',el:first('.mutes'),t:'Couper',x:'Coupe la source dans le casque, le vocal, ou les deux, sans toucher aux curseurs.'},
    {page:'mixeur',el:function(){return document.querySelector('.addtile')},t:'Ajouter une source',x:'Un jeu, Spotify, un autre micro : clique, choisis, c’est ajouté.'},
    {page:'mixeur',el:function(){return $('dock')},t:'Les sorties',x:'Le niveau de chaque sortie : casque, vocal et live. « Tout couper » est le bouton d’urgence ; le limiteur protège tes oreilles et ton public.'},
    {page:'mixeur',opt:true,el:function(){return vis(document.querySelector('.hbcard'))},t:'Renfort du casque',x:'Basses et niveau sonore, seulement dans ton casque. Ça remplace les améliorations Windows.'},
    {page:'mixeur',view:'adv',el:function(){return vis(document.querySelector('#adv-strips .strip'))||$('tab-adv')},t:'Vue Avancée',x:'Une tranche par source, avec son égaliseur et des préréglages (basses, voix claire, jeu…). La Vue Simple suffit pour streamer.'},
    {page:'voix',el:rail('voix'),t:'Voix',x:'Anti-bruit, voix nette, réverb, écho, plugins VST3 : tout ce qui transforme ton micro.'},
    {page:'soundboard',el:rail('soundboard'),t:'Soundboard',x:'Des sons à lancer d’un clic ou depuis ton deck, vers le casque, le vocal ou le live.'},
    {page:'sources',el:function(){return vis($('auto-box'))||vis(document.querySelector('#page-sources .modes'))||rail('sources')()},t:'Sources',x:'Applis, jeux et périphériques détectés. L’ajout automatique place seul les applis qui jouent du son ; les pistes fermées attendent et reviennent avec leurs réglages.'},
    {page:'sante',el:rail('sante'),t:'Santé',x:'Un grésillement ou du retard ? Regarde ici : latence et état du moteur.'},
    {page:'reglages',el:rail('reglages'),t:'Réglages',x:'Micro, casque, vocal, live, logiciel de stream. Au démarrage de Windows, Soriq se range près de l’horloge, sans fenêtre. L’assistant et la visite sont dans « À propos ».'},
    {page:'mixeur',el:null,t:'C’est tout !',x:'Tu peux streamer. Un souci ? La page Santé et les Réglages sont là pour t’aider.'}]}
function endTour(){
  if(!tour)return;document.removeEventListener('keydown',tour.keys,true);window.removeEventListener('resize',tour.place);window.removeEventListener('scroll',tour.place,true);
  tour.root.remove();var v=tour.view,back=tour.back;tour=null;
  setView(v,false);showPage('mixeur',true);
  if(back&&document.body.contains(back))back.focus()}
function startTour(){
  if(tour||wiz)return;
  var steps=tourSteps().filter(function(s){return !s.opt||(document.querySelector('.hbcard')&&!$('dock').classList.contains('shut'))}),i=0,origView=view;
  var hole=h('div',{class:'tourhole','aria-hidden':'true'}),pop=h('div',{class:'tourpop',role:'dialog','aria-modal':'true','aria-labelledby':'tour-title','aria-describedby':'tour-text'});
  var root=h('div',{class:'tourwrap'},[hole,pop]);document.body.appendChild(root);
  var back=document.activeElement;
  function place(){
    var s=steps[i],el=s.el&&s.el();
    var vw=window.innerWidth,vh=window.innerHeight,small=vw<=640;
    pop.classList.toggle('sheet',small);root.classList.toggle('dim',!el);
    if(el&&el.getBoundingClientRect){
      var r=el.getBoundingClientRect();
      if(r.width<2||r.height<2){el=null}else{
        var pad=6,hl=Math.max(0,r.left-pad),ht=Math.max(0,r.top-pad),hw=Math.min(vw-hl,r.width+pad*2),hh=Math.min(vh-ht,r.height+pad*2);
        hole.style.display='block';hole.style.left=hl+'px';hole.style.top=ht+'px';hole.style.width=hw+'px';hole.style.height=hh+'px';
        if(small){pop.style.left='';pop.style.top='';return}
        var pw=pop.offsetWidth,ph=pop.offsetHeight,g=16,x,y;
        if(hl+hw+g+pw<=vw){x=hl+hw+g;y=ht}
        else if(hl-g-pw>=0){x=hl-g-pw;y=ht}
        else if(ht+hh+g+ph<=vh){x=hl;y=ht+hh+g}
        else if(ht-g-ph>=0){x=hl;y=ht-g-ph}
        else{x=Math.max(8,(vw-pw)/2);y=Math.max(8,vh-ph-12)}
        x=Math.max(8,Math.min(vw-pw-8,x));y=Math.max(8,Math.min(vh-ph-8,y));
        pop.style.left=x+'px';pop.style.top=y+'px';return}}
    hole.style.display='none';
    if(small){pop.style.left='';pop.style.top=''}
    else{pop.style.left=Math.max(8,(vw-pop.offsetWidth)/2)+'px';pop.style.top=Math.max(8,(vh-pop.offsetHeight)/2)+'px'}}
  function show(){
    var s=steps[i];
    if(s.page==='mixeur'){var wv=s.view||'simple';if(view!==wv)setView(wv,false);else showPage('mixeur',false)}else showPage(s.page,false);
    pop.textContent='';
    var nxt=h('button',{class:'btn primary',type:'button',id:'tour-next',text:i===steps.length-1?'Terminer':'Suivant'}),prv=h('button',{class:'btn',type:'button',id:'tour-prev',text:'Précédent'}),qt=h('button',{class:'btn',type:'button',id:'tour-quit',text:'Quitter la visite'});
    nxt.addEventListener('click',function(){if(i>=steps.length-1)endTour();else{i++;show()}});
    prv.addEventListener('click',function(){if(i>0){i--;show()}});qt.addEventListener('click',endTour);
    pop.appendChild(h('p',{class:'wizstep',text:'Visite guidée · '+(i+1)+' sur '+steps.length}));
    pop.appendChild(h('h2',{id:'tour-title',text:s.t}));pop.appendChild(h('p',{id:'tour-text',class:'wiztxt',text:s.x}));
    var foot=h('div',{class:'pickfoot wizfoot'});if(i<steps.length-1)foot.appendChild(qt);if(i>0)foot.appendChild(prv);foot.appendChild(nxt);pop.appendChild(foot);
    setTimeout(function(){if(!tour)return;var el=s.el&&s.el();if(el&&el.scrollIntoView)el.scrollIntoView({block:'center',inline:'center'});
      setTimeout(function(){if(!tour)return;place();nxt.focus()},50)},60)}
  tour={root:root,view:origView,back:back,place:place,keys:trapKeys(pop,endTour)};
  document.addEventListener('keydown',tour.keys,true);window.addEventListener('resize',place);window.addEventListener('scroll',place,true);
  show()}

/* ---- boucle ---- */
var busy=false,wake=0;
/* ---- périphérique débranché : le moteur le signale (« lost » dans l'état) et le reprend seul ---- */
var lostKey='',lostSeen={};
function lostLine(l){
  if(l.stuck)return [l.name,' est revenu, mais Windows refuse de le rouvrir. Ferme le logiciel qui l’utilise, Soriq réessaie tout seul.'];
  var title=l.role==='mic'?'Micro débranché':l.role==='head'?'Casque débranché':l.role==='stream'?'Sortie Vocal introuvable':l.role==='obs'?'Sortie Live introuvable':'Entrée débranchée';
  var help=l.role==='stream'||l.role==='obs'?'Soriq la reprend dès qu’elle revient, le reste continue.':'Rebranche, Soriq reprend tout seul. Le reste continue, et tu peux en choisir un autre dans Réglages.';
  return [title,l.name+'. '+help]}
function renderLost(list){
  list=list||[];var now={};list.forEach(function(l){now[l.role+'|'+l.name]=l.name});
  Object.keys(lostSeen).forEach(function(k){if(!(k in now))toast(lostSeen[k]+' : reconnecté',true)});lostSeen=now;
  var key=list.map(function(l){return l.role+'|'+l.name+'|'+(l.stuck?1:0)}).join('\n');
  if(key===lostKey)return;lostKey=key;var box=$('lostbar');box.textContent='';box.hidden=!list.length;
  list.forEach(function(l){var x=lostLine(l);box.appendChild(h('p',{},[h('b',{text:x[0]}),document.createTextNode((l.stuck?'':' : ')+x[1])]))})}
var navSeen=0;
function goNav(n){if(!n||n.id===navSeen)return;navSeen=n.id;if(n.ms<15000){setTab='audio';setKey='';showPage('reglages',true)}}   /* clic sur un popup « nouveau périphérique » */
function tick(){
  if(busy||restarting)return;busy=true;var t0=Date.now();
  api('GET','/v1/state').then(function(st){setConn(true);renderLost(st.lost);goNav(st.nav);OBS_ON=!!(st.master&&st.master.obs_on);VOD_ON=!!(st.master&&st.master.vod_on);if(t0>=autoStamp)renderAuto(st.auto_add);if(t0>=waitStamp){renderWaiting(st.waiting)}if(t0>=vstStamp)renderVst(st.vst||null,false);renderObs(st);renderSettings(st);renderVoice(st);renderOut(st);if(wiz)wiz.update(st);maybeAssistant(st);if(page==='sources')renderActive(st.sources);if(view==='adv')renderAdv(st);else renderSources(st.sources)}).catch(function(e){if(String(e.message)!=='401')setConn(false)}).then(function(){busy=false});}
function refreshNow(){tick()}
$('why-btn2').addEventListener('click',openDiag);
loadProfiles();setInterval(loadProfiles,1500);
var padBusy=false;
function refreshPads(force){if(padBusy&&!force)return;padBusy=true;api('GET','/v1/pads').then(function(r){renderPads(r)}).catch(function(){}).then(function(){padBusy=false})}
setInterval(tick,100);
(function loop(){refreshPads();setTimeout(loop,anyPlaying||Object.keys(padsPlaying).length?150:500)})();
/* icône de l'onglet / de la fenêtre : le même symbole que l'en-tête, sur fond sombre (fabriquée ici : la CSP interdit toute ressource externe) */
(function(){try{var lg=document.querySelector('.logo svg');if(!lg)return;var c=lg.cloneNode(true);c.setAttribute('viewBox','0 0 256 256');c.setAttribute('width','64');c.setAttribute('height','64');c.removeAttribute('aria-hidden');
  var bg=document.createElementNS(c.namespaceURI,'rect');bg.setAttribute('width','256');bg.setAttribute('height','256');bg.setAttribute('rx','56');bg.setAttribute('fill','#0B0B14');c.insertBefore(bg,c.firstChild);
  var l=document.createElement('link');l.rel='icon';l.type='image/svg+xml';l.href='data:image/svg+xml;charset=utf-8,'+encodeURIComponent(new XMLSerializer().serializeToString(c));document.head.appendChild(l)}catch(e){}})();
var saved=null,dockSaved=null;try{saved=localStorage.getItem('soriq-view');dockSaved=localStorage.getItem('soriq-dock')}catch(e){}
padSetup();applyLook();loadCandidates();
if(dockSaved==='0')setDock(true,false);
if(saved==='adv'){view='adv';$('tab-simple').setAttribute('aria-pressed','false');$('tab-adv').setAttribute('aria-pressed','true')}
showPage(location.hash.replace('#','')||'mixeur',false);
})();
/* écran d'ouverture : une fois par fenêtre, jamais dans un navigateur piloté (tests), clic ou touche pour passer */
(function(){
  var sp=document.getElementById('splash');if(!sp)return;
  var force=/[?&]splash=1/.test(location.search),seen=false;
  var inApp=/[?&]app=1/.test(location.search),fromTray=/[?&]tray=1/.test(location.search);   /* inApp : la fenêtre Soriq ouverte par le programme ; fromTray : ouverte depuis l'icône près de l'horloge */
  function maxi(){if(!inApp)return;try{var tk=document.querySelector('meta[name="soriq-token"]');fetch('/v1/window/maximize',{method:'POST',headers:{'X-Soriq-Token':tk?tk.content:''},cache:'no-store',credentials:'omit'}).catch(function(){})}catch(e){}}
  if(fromTray&&!force){sp.remove();maxi();return}   /* depuis l'icône : pas d'animation, la fenêtre s'ouvre directement en grand */
  try{seen=sessionStorage.getItem('soriq-splash')==='1'}catch(e){}
  if((navigator.webdriver&&!force)||(seen&&!force)){sp.remove();return}
  try{sessionStorage.setItem('soriq-splash','1')}catch(e){}
  var done=false;
  function end(){if(done)return;done=true;sp.classList.add('out');setTimeout(function(){sp.remove()},450);maxi()}
  sp.addEventListener('click',end);document.addEventListener('keydown',end,{once:true});
  var reduced=window.matchMedia&&matchMedia('(prefers-reduced-motion: reduce)').matches;
  setTimeout(end,reduced?900:2900);
})();
</script>
</body>
</html>
)SORIQUI";
static const char* const kCsp = "default-src 'none'; script-src 'sha256-aId5HikoslOroEbFhWu4uay6Wn6Y8Jg75KeUenDVz/U='; style-src 'sha256-peqEG6KNYjbgYXXSEGmRw/U5WpCqSEP7JGAS8Gkt3b0='; img-src data:; connect-src 'self' https://api.github.com; base-uri 'none'; form-action 'none'; frame-ancestors 'none'";
static const char* const kHtmlEn = R"SORIQUI(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="soriq-token" content="%%SORIQ_TOKEN%%">
<title>Soriq · Simple view</title>
<style>
:root{--bg:#0D0A18;--surface:#171228;--surface2:#211A38;--border:#34294F;--input:#8A7CB0;--text:#F3F0FA;--muted:#B4AACB;--accent:#FF2E9A;--on-accent:#12060D;--cyan:#21E6D1;--on-cyan:#04201C;--violet:#B58CFF;--danger:#FF6B6B;--ok:#3DDC97;--warn:#FFC247;--clip:#FF4D4D}
*{box-sizing:border-box}
html,body{margin:0;background:var(--bg);color:var(--text);font:14px/20px system-ui,"Segoe UI",Roboto,sans-serif}
button,input,summary{font:inherit;color:inherit}
:focus-visible{outline:2px solid var(--cyan);outline-offset:2px}
header{display:flex;align-items:center;gap:16px;padding:12px 24px;border-bottom:1px solid var(--border);background:var(--surface);flex-wrap:wrap}
.logo{display:flex;align-items:center;gap:10px;font-size:20px;line-height:28px;font-weight:700;letter-spacing:-.01em;color:var(--text)}
.chip{padding:2px 10px;border-radius:999px;border:1px solid var(--border);font-size:12px;line-height:16px;font-weight:600;color:var(--muted)}
.chip.ok{color:var(--ok);border-color:var(--ok)}.chip.bad{color:var(--danger);border-color:var(--danger)}
.spacer{flex:1}.nomargin{margin:0}
.restart{display:flex;align-items:center;gap:8px;flex-wrap:wrap}#restart-ask[hidden],#audio-note[hidden]{display:none}#restart-ask{display:flex;align-items:center;gap:8px;flex-wrap:wrap}.btn.warn{border-color:var(--danger);color:var(--danger)}
main{display:grid;grid-template-columns:repeat(auto-fit,minmax(340px,1fr));gap:16px;padding:16px 24px 32px;max-width:1500px;margin:0 auto}
section{background:var(--surface);border:1px solid var(--border);border-radius:16px;padding:16px}
h2{font-size:16px;line-height:24px;margin:0 0 4px;font-weight:600}
.hint{color:var(--muted);font-size:12px;line-height:16px;margin:0 0 12px}
.health .hl{font-size:13px;line-height:18px;margin:0 0 4px;font-variant-numeric:tabular-nums;overflow-wrap:anywhere}.health .verdict{font-size:13px;line-height:18px;margin:6px 0 8px;font-weight:600}.health .verdict.ok{color:var(--ok)}.health .verdict.bad{color:var(--danger)}.health .verdict.wait{color:var(--muted)}.health .verdict.warn{color:var(--warn,#FFC857)}
.health table{border-collapse:collapse;font-size:12px;line-height:16px;margin:6px 0 8px;font-variant-numeric:tabular-nums}.health th,.health td{padding:2px 14px 2px 0;text-align:left;font-weight:400}.health thead th{color:var(--muted)}.health .n{text-align:right;white-space:nowrap}.health td.worst{color:var(--cyan);font-weight:600}
.health .tools{display:flex;gap:8px;flex-wrap:wrap;margin-top:8px}.health details{margin-top:6px}.health textarea[hidden]{display:none}.health textarea{width:100%;min-height:120px;margin-top:8px;background:var(--bg);border:1px solid var(--input);border-radius:6px;padding:6px;font:12px/16px ui-monospace,Consolas,monospace}
.card{background:var(--surface2);border:1px solid var(--border);border-radius:10px;padding:12px;margin-bottom:12px}
.card h3{margin:0;font-size:14px;line-height:20px;font-weight:600;overflow-wrap:anywhere}
.row{display:grid;grid-template-columns:96px minmax(0,1fr) 52px 68px;gap:8px;align-items:center;margin-top:8px}
.row label{font-size:12px;line-height:16px;color:var(--muted)}
.row .val{font:600 12px/16px ui-monospace,Consolas,monospace;text-align:right}
input[type=range]{width:100%;accent-color:var(--accent);height:24px;margin:0}
.btn{background:var(--surface);border:1px solid var(--input);border-radius:6px;padding:4px 10px;cursor:pointer;min-height:32px}
.btn:hover{border-color:var(--cyan)}
.btn[aria-pressed=true]{background:var(--accent);border-color:var(--accent);color:var(--on-accent);font-weight:600}
.btn.on{background:var(--cyan);border-color:var(--cyan);color:var(--on-cyan);font-weight:600}
.btn.danger[aria-pressed=true]{background:var(--danger);border-color:var(--danger)}
.btn:disabled{opacity:.5;cursor:default}
.meter{height:8px;border-radius:4px;background:var(--bg);border:1px solid var(--border);overflow:hidden;margin-top:8px}
.meter i{display:block;height:100%;width:0;background:var(--ok);transition:width 60ms linear}
.meter i.warn{background:var(--warn)}.meter i.clip{background:var(--clip)}
.meterline{display:flex;justify-content:space-between;font:600 12px/16px ui-monospace,Consolas,monospace;color:var(--muted);margin-top:4px}
.fx{display:flex;gap:8px;flex-wrap:wrap;margin-top:12px}
.fx .btn{flex:1 1 140px;text-align:left}
.fxh{margin:14px 0 0;font-size:13px;line-height:18px;font-weight:600;opacity:.85}
.fx small{display:block;font-weight:400;font-size:12px;line-height:16px;opacity:.85}
details{margin-top:12px}summary{cursor:pointer;color:var(--violet);font-weight:600}
.calib{margin-top:12px;padding:12px;border:1px dashed var(--violet);border-radius:10px}
.calib p{margin:0 0 8px}.calib .big{font-size:20px;line-height:28px;font-weight:600}
.calib .bar{height:6px;border-radius:3px;background:var(--bg);overflow:hidden}.calib .bar i{display:block;height:100%;width:0;background:var(--violet)}
.pads{display:grid;grid-template-columns:repeat(auto-fill,minmax(150px,1fr));gap:8px}
.pad{background:var(--surface2);border:1px solid var(--border);border-radius:10px;padding:8px;display:flex;flex-direction:column;gap:8px}
.pad .go{min-height:56px;border-radius:6px;border:1px solid var(--input);background:var(--surface);cursor:pointer;text-align:left;padding:8px;overflow-wrap:anywhere}
.pad .go:hover{border-color:var(--cyan)}
.pad .go b{display:block;font-weight:600}.pad .go span{color:var(--muted);font-size:12px;line-height:16px}
.pad.playing .go{background:var(--accent);border-color:var(--accent);color:var(--on-accent);box-shadow:0 0 14px rgba(255,46,154,.6)}
.pad.playing .go span{color:var(--on-accent)}
.pad .dest{display:flex;gap:4px}.pad .dest .btn{flex:1;min-height:28px;padding:2px 4px;font-size:12px}
.tools{display:flex;gap:8px;margin-bottom:12px;flex-wrap:wrap}
.empty{color:var(--muted);padding:12px;border:1px dashed var(--border);border-radius:10px}
#toast{position:fixed;left:50%;bottom:16px;transform:translateX(-50%);background:var(--surface2);border:1px solid var(--danger);color:var(--text);padding:8px 16px;border-radius:10px;display:none;z-index:5}
[hidden]{display:none!important}
#simple-pads-slot{display:contents}
.views{display:flex;gap:4px;border:1px solid var(--border);border-radius:8px;padding:2px}
.views .btn{border-color:transparent;min-height:28px}
.adv{display:flex;flex-direction:column;gap:16px;padding:16px 24px 32px;max-width:1500px;margin:0 auto}
.console{display:flex;gap:12px;overflow-x:auto;align-items:flex-start;padding-bottom:8px}
.strip{flex:0 0 auto;width:214px;background:var(--surface2);border:1px solid var(--border);border-radius:12px;padding:12px;display:flex;flex-direction:column;gap:8px}
.strip.master{width:150px;border-color:var(--violet)}
.strip h3{margin:0;font-size:14px;line-height:20px;font-weight:600;overflow-wrap:anywhere}
.faders{display:flex;gap:6px;justify-content:space-between;align-items:flex-end}
.fcol{display:flex;flex-direction:column;align-items:center;gap:4px;width:56px}
.fcol label,.fcol .lab{font-size:11px;line-height:14px;color:var(--muted);text-align:center}
.vf{position:relative;width:36px;height:180px}
.vf input{position:absolute;left:50%;top:50%;width:180px;height:36px;margin:0;transform:translate(-50%,-50%) rotate(-90deg)}
.vm{width:14px;height:180px;background:var(--bg);border:1px solid var(--border);border-radius:4px;display:flex;align-items:flex-end;overflow:hidden}
.vm i{display:block;width:100%;height:0;background:var(--ok);transition:height 60ms linear}
.vm i.warn{background:var(--warn)}.vm i.clip{background:var(--clip)}
.db{font:600 12px/16px ui-monospace,Consolas,monospace;color:var(--text)}
.mini{display:flex;flex-wrap:wrap;gap:4px}
.mini .btn{min-height:28px;padding:2px 8px;font-size:12px;flex:1 1 auto}
.mini small{display:block;font-weight:400;font-size:11px;line-height:14px;opacity:.9}
.mini .btn:has(small){text-align:left;min-height:44px}
.chain{color:var(--muted);font-size:12px;line-height:16px;margin:0 0 8px}
.rackcard{margin-bottom:16px}
.rack{display:grid;grid-template-columns:repeat(auto-fill,minmax(300px,1fr));gap:12px;margin-top:8px}
.unit{border:1px solid var(--border);border-radius:10px;padding:10px;background:var(--surface2)}
.unit .head{display:flex;justify-content:space-between;align-items:center;gap:8px}
.unit .head b{font-weight:600}.unit .head small{display:block;color:var(--muted);font-size:12px;line-height:16px}
.rrow{display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1.3fr) 96px;gap:8px;align-items:center;margin-top:6px}
.rrow label{font-size:12px;line-height:16px;color:var(--muted)}
.rrow .val{font:600 12px/16px ui-monospace,Consolas,monospace;text-align:right}
.matrix{border-collapse:collapse;width:100%;max-width:640px}
.matrix th,.matrix td{padding:6px 10px;border-bottom:1px solid var(--border);text-align:left;font-weight:400}
.matrix th{color:var(--muted);font-size:12px}
.matrix .btn{min-width:92px}
.autobox{border:1px solid var(--border);border-radius:8px;padding:10px 12px;margin:0 0 12px}
.autobox .tools{margin-bottom:6px}.autobox .hint{margin:0 0 6px}.autobox .hint:last-child{margin-bottom:0}
.autoign{display:flex;flex-wrap:wrap;gap:6px;margin:6px 0 0}.autoign .btn{min-height:32px;padding:4px 10px;font-size:12px}
.addrow{display:flex;justify-content:space-between;align-items:center;gap:12px;padding:8px 0;border-bottom:1px solid var(--border)}
.addrow b{font-weight:600;overflow-wrap:anywhere}.addrow small{display:block;color:var(--muted);font-size:12px;line-height:16px}
.modes{width:max-content;max-width:100%;margin:0 0 8px}
.kind{display:inline-block;margin-left:8px;padding:0 8px;border-radius:999px;border:1px solid var(--violet);color:var(--violet);font-size:11px;line-height:16px;font-weight:600;vertical-align:middle}
.cardhead{display:flex;justify-content:space-between;align-items:flex-start;gap:8px}
.who{display:flex;align-items:center;gap:8px;min-width:0;flex:1 1 auto}
.acts{display:flex;gap:4px;flex:0 0 auto;flex-wrap:wrap;justify-content:flex-end}
.appico{flex:0 0 auto;width:24px;height:24px;border-radius:6px;overflow:hidden;display:inline-flex;align-items:center;justify-content:center}
.appico img{width:24px;height:24px;display:block}
.appico.dev{border:1px solid var(--border);color:var(--cyan)}
.appico.ph{border:1px solid var(--violet);color:var(--violet);font-size:12px;line-height:16px;font-weight:700}
input.rn{width:100%;min-width:0;min-height:32px;padding:2px 8px;border-radius:8px;border:1px solid var(--cyan);background:var(--surface2);color:inherit;font:inherit;font-size:14px}
.btn.rm{min-height:28px;padding:2px 8px;font-size:12px;flex:0 0 auto}
.teqbox{margin-top:12px}.teq{margin-top:8px;max-width:440px}
.teqhead{display:flex;justify-content:space-between;align-items:center;gap:8px;margin-bottom:8px}
.teqcurve{width:100%;height:auto;display:block;background:var(--bg);border:1px solid var(--border);border-radius:8px}
.teqcurve .g{stroke:var(--border);stroke-width:1;fill:none}.teqcurve .z{stroke:var(--input);stroke-width:1;fill:none}
.teqcurve .c{stroke:var(--cyan);stroke-width:2;fill:none}.teqcurve.off .c{stroke:var(--muted);stroke-dasharray:4 3}
.teqcurve text{fill:var(--muted);font-size:9px}.teqcurve circle{fill:var(--accent);stroke:var(--bg);stroke-width:1}.teqcurve.off circle{fill:var(--muted)}
.teqbands{display:flex;justify-content:space-between;margin-top:8px}
.teq .vf{height:120px}.teq .vf input{width:120px}
.teq .lab{min-height:28px;display:flex;align-items:flex-end}.teq .hz{font-size:11px;line-height:14px;color:var(--muted)}
.teqpre .btn{flex:1 1 96px;text-align:center}
.vstnote{border:1px solid var(--danger);border-radius:8px;padding:8px 12px;margin:0 0 12px;display:flex;gap:8px;align-items:center;justify-content:space-between;flex-wrap:wrap}
.vstslot{background:var(--surface2);border:1px solid var(--border);border-radius:10px;padding:12px;margin-bottom:8px}
.vstslot h3{font-size:14px;line-height:20px;margin:0;font-weight:600;min-width:0;overflow-wrap:anywhere}
.vstslot .sub{color:var(--muted);font-size:12px;line-height:16px;margin:2px 0 8px;overflow-wrap:anywhere}
.vstslot .bar{display:flex;gap:6px;flex-wrap:wrap;align-items:center}
.vstslot .bar .btn{min-height:32px;font-size:12px;padding:2px 10px}
.vstslot select{min-height:32px;max-width:100%;background:var(--surface);color:inherit;border:1px solid var(--input);border-radius:6px;padding:2px 8px;font:inherit;font-size:13px}
.vstslot .err{color:var(--danger);font-size:12px;line-height:16px;margin:4px 0 8px;overflow-wrap:anywhere}
.vstslot .warn{color:var(--muted);font-size:12px;line-height:16px;margin:6px 0 0}
.vstparams{margin-top:8px;display:grid;gap:6px}
.vstparam{display:grid;grid-template-columns:minmax(80px,140px) minmax(0,1fr) minmax(48px,90px);gap:8px;align-items:center;font-size:12px}
.vstparam b{font-weight:400;overflow-wrap:anywhere}.vstparam span{color:var(--muted);text-align:right;overflow-wrap:anywhere}
.vstdirs{margin-top:8px;display:grid;gap:4px}.vstdirs .d{display:flex;gap:6px;align-items:center;justify-content:space-between;font-size:12px;color:var(--muted);overflow-wrap:anywhere}
.vstdirs input[type=text]{flex:1 1 220px;min-width:0;min-height:32px;background:var(--surface);color:inherit;border:1px solid var(--input);border-radius:6px;padding:2px 8px;font:inherit;font-size:13px}
#simple-add-slot,#adv-add-slot,#simple-vst-slot,#adv-vst-slot{display:contents}
.obs code{background:var(--bg);border:1px solid var(--border);border-radius:6px;padding:1px 6px;font:inherit;font-size:13px;overflow-wrap:anywhere}
.obs table{border-collapse:collapse;width:100%;margin:4px 0 8px}.obs th,.obs td{padding:6px 10px;border-bottom:1px solid var(--border);text-align:left;font-weight:400;font-size:13px;overflow-wrap:anywhere;vertical-align:top}.obs th{color:var(--muted);font-size:12px}
.obs td.st{white-space:nowrap}.obs td.st.off{color:var(--muted)}
#simple-obs-slot,#adv-obs-slot{display:contents}
.addact{display:flex;gap:6px;align-items:center;flex-wrap:wrap;justify-content:flex-end}
#sec-obs{grid-column:1/-1}
@media (max-width:520px){main,.adv{padding:12px}.row{grid-template-columns:70px minmax(0,1fr) 48px 62px}}
/* ---- cadre commun (design A « Studio néon propre ») ---- */
.top{position:sticky;top:0;z-index:6;padding:8px 16px;gap:12px;flex-wrap:nowrap;min-height:56px}
.engine{position:relative}
.chipbtn{display:inline-flex;align-items:center;gap:8px;min-height:40px;padding:0 14px;border:1px solid var(--border);border-radius:999px;background:var(--surface2);cursor:pointer}
.chipbtn:hover{border-color:var(--cyan)}
.chipbtn .chip{border:0;padding:0}
.chipbtn::after{content:"";width:0;height:0;border-left:5px solid transparent;border-right:5px solid transparent;border-top:6px solid var(--muted)}
.menu{position:absolute;right:0;top:calc(100% + 8px);width:min(340px,calc(100vw - 24px));background:var(--surface2);border:1px solid var(--border);border-radius:12px;padding:12px;z-index:8;box-shadow:0 14px 36px rgba(0,0,0,.55)}
.menu .restart{flex-direction:column;align-items:stretch}.menu .btn{min-height:40px;text-align:left}
.menu #restart-ask{flex-direction:column;align-items:stretch}
.top .views .btn{min-height:40px;padding:4px 14px}
.shell{display:grid;grid-template-columns:84px minmax(0,1fr) auto;align-items:start}
.rail{position:sticky;top:56px;height:calc(100vh - 56px);display:flex;flex-direction:column;gap:4px;padding:12px 8px;background:var(--surface);border-right:1px solid var(--border);overflow-y:auto}
.rb{display:flex;flex-direction:column;align-items:center;justify-content:center;gap:4px;min-height:60px;padding:6px 2px;border:1px solid transparent;border-radius:12px;background:transparent;color:var(--muted);cursor:pointer;font-size:11px;line-height:14px;font-weight:600}
.rb:hover{color:var(--text);border-color:var(--border)}
.rb[aria-current=page]{color:var(--accent);background:var(--surface2);border-color:var(--accent);box-shadow:0 0 14px rgba(255,46,154,.35)}
.rb svg{display:block}
.stage{min-width:0}
.stage main{max-width:1500px;margin:0 auto;padding:16px 20px 32px}
.stage main.adv{padding:16px 20px 32px}
.dock{position:sticky;top:56px;width:248px;height:calc(100vh - 56px);background:var(--surface);border-left:1px solid var(--border);padding:14px;overflow-y:auto}
.dock.shut{width:64px;padding:14px 8px}
.dock.shut .dockbody,.dock.shut .dockhint{display:none}
.dockhead{display:flex;align-items:center;justify-content:space-between;gap:8px;margin-bottom:8px}
.dock.shut .dockhead h2{display:none}.dock.shut .dockhead{justify-content:center}
.dockhead h2{margin:0}
.dockbtn{min-height:40px;min-width:40px;padding:2px 8px}
.dockmeters{display:flex;gap:12px;justify-content:center;margin-bottom:12px}
.dockcol{display:flex;flex-direction:column;align-items:center;gap:6px;width:84px}
.dockcol h3{margin:0;font-size:12px;line-height:16px;font-weight:600;color:var(--muted)}
.dockcol .vm{width:22px;height:200px}
.dockbody .card{margin-bottom:12px}
.dockbody .row{grid-template-columns:minmax(0,1fr) 56px}
.dockbody .row .btn{grid-column:1/-1}
.vm{position:relative}
.vm::after{content:"";position:absolute;inset:0;pointer-events:none;background:repeating-linear-gradient(to top,transparent 0 5px,var(--bg) 5px 7px)}
#sources{display:grid;grid-template-columns:repeat(auto-fill,minmax(256px,268px));gap:12px;align-items:start;justify-content:start;max-width:1388px;padding-bottom:8px}
.chan{flex:0 0 auto;width:268px;margin:0;display:flex;flex-direction:column;gap:10px;padding:12px;border-radius:14px}
.chan .cardhead{background:var(--bg);border:1px solid var(--border);border-radius:10px;padding:8px;flex-direction:column;align-items:stretch}
.chan .cardhead .acts{justify-content:flex-start}.chan .btn.rm{min-height:40px;padding:2px 12px;font-size:12px}
.chan .tools2{display:flex;gap:6px}.chan .tools2 .btn{flex:1;min-height:40px;font-size:12px}
.chbody{display:flex;gap:6px;justify-content:space-between;align-items:flex-end}
.chan .fcol{width:88px}.chan .fcol:first-child{width:36px}
.chan .fcol .lab{min-height:42px;display:flex;align-items:flex-end;justify-content:center}
.chan .vf{height:200px}.chan .vf input{width:200px}
.chan .vm{height:200px}
.mutebtn{min-height:48px;width:100%}
.gainlab{display:flex;flex-direction:column;align-items:stretch;gap:0;font-size:11px;line-height:14px;color:var(--muted);width:100%;text-align:center}.gainlab input{height:32px}
.chan .fx .btn{flex:1 1 100%;min-height:40px}
.chan .fx small{display:none}
.chan details{margin-top:4px}.chan summary{min-height:40px;display:flex;align-items:center}
.btn.on::before{content:"";display:inline-block;width:8px;height:8px;border-radius:50%;background:currentColor;margin-right:6px;vertical-align:1px}
.page-hd{margin:0 0 12px}
.page-hd h2{font-size:20px;line-height:28px}
@media (max-width:1100px){.shell{grid-template-columns:72px minmax(0,1fr)}.dock{grid-column:1/-1;position:static;width:auto;height:auto;border-left:0;border-top:1px solid var(--border)}.dock.shut{width:auto}.dockmeters{justify-content:flex-start}.dockcol .vm{height:120px}}
@media (max-width:640px){.shell{grid-template-columns:minmax(0,1fr);padding-bottom:68px}.rail{position:fixed;left:0;right:0;top:auto;bottom:0;z-index:7;height:auto;flex-direction:row;justify-content:space-between;padding:6px;border-right:0;border-top:1px solid var(--border);overflow-x:auto}.rb{flex:1 1 0;min-width:0;min-height:52px;font-size:10px;padding:6px 0}.top{flex-wrap:wrap}.stage main,.stage main.adv{padding:12px}#sources{flex-direction:column;align-items:stretch}.chan{width:auto}.chbody{justify-content:space-around}}
/* ---- fidélité aux images de référence ---- */
body{background:radial-gradient(1100px 520px at 72% -8%,rgba(123,47,247,.13),transparent 62%),var(--bg)}
header.top{background:rgba(13,10,24,.94);min-height:64px;padding:8px 20px;gap:14px}
.logo{font-size:30px;line-height:36px;font-weight:700;margin-right:6px}.logo svg{width:38px;height:42px}
.chipbtn{border-radius:12px;min-height:44px;padding:0 16px;gap:10px;background:var(--surface)}
.chip::before{content:"";display:inline-block;width:10px;height:10px;border-radius:50%;background:var(--muted);margin-right:9px;vertical-align:-1px}
.chip.ok::before{background:var(--ok);box-shadow:0 0 8px var(--ok)}.chip.bad::before{background:var(--danger);box-shadow:0 0 8px var(--danger)}
.chipbtn .chip,.chipbtn .chip.ok,.chipbtn .chip.bad{border:0;padding:0;font-size:15px;line-height:20px;font-weight:500;color:var(--text)}
.top .views{border:1px solid var(--border);border-radius:12px;padding:3px;gap:2px;background:var(--surface)}
.top .views .btn{min-height:40px;padding:4px 20px;border:0;border-radius:9px;background:none;font-size:15px;color:var(--muted)}
.top .views .btn[aria-pressed=true]{background:var(--accent);color:var(--on-accent);font-weight:600;box-shadow:0 0 16px rgba(255,46,154,.55)}
.top{min-height:64px}.rail{top:64px;height:calc(100vh - 64px)}.dock{top:64px}
.ptitle{grid-column:1/-1;margin:0 0 4px;font-size:34px;line-height:42px;font-weight:700;letter-spacing:-.01em}
.sub{font-size:20px;line-height:28px;font-weight:700;margin:0}
.stage main>section.flat{grid-column:1/-1;background:none;border:0;padding:0}
.panel{background:rgba(23,18,40,.55);border:1px solid var(--border);border-radius:18px;padding:20px}
section.panel{grid-column:1/-1}
.phead{display:flex;align-items:center;justify-content:space-between;gap:10px;margin-bottom:8px}
.stage main>section{border-radius:18px}
.hint{font-size:13px;line-height:18px}
/* curseurs : piste remplie en rose jusqu'à la poignée */
input[type=range]{-webkit-appearance:none;appearance:none;background:transparent;height:28px;--p:0%}
input[type=range]::-webkit-slider-runnable-track{height:6px;border-radius:3px;background:linear-gradient(to right,var(--accent) var(--p),#2A2142 var(--p))}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:18px;height:18px;margin-top:-6px;border-radius:50%;background:#FF4FB0;border:2px solid #FFD0EA;box-shadow:0 0 10px rgba(255,46,154,.7)}
input[type=range]::-moz-range-track{height:6px;border-radius:3px;background:#2A2142}
input[type=range]::-moz-range-progress{height:6px;border-radius:3px;background:var(--accent)}
input[type=range]::-moz-range-thumb{width:14px;height:14px;border-radius:50%;background:#FF4FB0;border:2px solid #FFD0EA}
/* niveaux : segments LED cyan > violet > rose */
.vm{background:#120D20;border-radius:5px}
.vm::after{background:repeating-linear-gradient(to top,transparent 0 5px,#120D20 5px 7px)}
.vm i,.vm i.warn,.vm i.clip{background:linear-gradient(to top,#21E6D1 0,#21E6D1 45%,#7AA2FF 62%,#B58CFF 76%,#FF2E9A 92%);background-size:100% var(--vh,176px);background-position:bottom;background-repeat:no-repeat}
.metwrap{position:relative;display:flex;gap:4px;height:200px}
.scale{position:relative;width:34px;flex:0 0 34px}
.scale span{position:absolute;left:0;right:0;transform:translateY(-50%);font:12px/14px ui-monospace,Consolas,monospace;color:var(--muted);padding-left:4px;white-space:nowrap}
/* tranches du mixeur */
.chan{width:296px;padding:16px;border-radius:18px;background:linear-gradient(180deg,rgba(33,26,56,.6),rgba(23,18,40,.6));gap:12px}
.chan .cardhead{background:none;border:0;padding:0;gap:4px}
.chan .who{gap:12px}
.chan .who h3{flex:1;min-width:0;background:var(--bg);border:1px solid var(--border);border-radius:12px;padding:9px 12px;font-size:15px;line-height:22px}
.chan .kind{display:none}
.chan .acts{justify-content:flex-end;gap:2px}
.chan .btn.rm{border:0;background:none;color:var(--muted);text-decoration:underline;text-underline-offset:3px;font-size:12px}
.chan .btn.rm:hover{color:var(--text)}
.appico{width:44px;height:44px;border-radius:50%;font-size:20px}
.appico img{width:30px;height:30px;border-radius:6px}
.appico.dev{border:2px solid var(--cyan);color:var(--cyan)}.appico.dev svg{width:22px;height:22px}
.appico.dev[data-glyph=mic]{border-color:var(--accent);color:var(--accent);box-shadow:0 0 12px rgba(255,46,154,.35)}
.appico.ph{border:0;color:#fff;font-weight:700}
.appico.pc0{background:#12B886;color:#04201C}.appico.pc1{background:#4B4DEB}.appico.pc2{background:#9B5CF6}.appico.pc3{background:#14B8D4;color:#04201C}.appico.pc4{background:#F0328F}
.chan .chbody{gap:4px}
.chan .fcol{width:92px}.chan .fcol.metcol{width:58px}
.chan .metwrap .vm{width:16px;flex:0 0 16px;height:178px;margin:11px 0;--vh:176px}
.chan .vf{width:48px;height:200px}.chan .vf input{width:200px;height:48px}
.chan .vf input::-webkit-slider-runnable-track{height:8px;border-radius:4px;background:linear-gradient(to right,var(--accent) var(--p),#241C3A var(--p))}
.chan .vf input::-webkit-slider-thumb{width:22px;height:40px;margin-top:-16px;border:0;border-radius:7px;background:linear-gradient(90deg,transparent 9px,rgba(18,6,13,.55) 9px,rgba(18,6,13,.55) 12px,transparent 12px) center/100% 16px no-repeat,linear-gradient(90deg,#FF6BC0,#FF2E9A);box-shadow:0 0 12px rgba(255,46,154,.7)}
.chan .vf input::-moz-range-thumb{width:22px;height:40px;border:0;border-radius:7px;background:#FF4FB0}
.chan .fcol .db{background:var(--bg);border:1px solid var(--border);border-radius:999px;padding:1px 10px;font-size:13px}
.chan .metcol .db{border:0;background:none;color:var(--muted);padding:0}
.chan .gainlab input{height:24px}
.mutes{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.mutebtn{display:flex;align-items:center;justify-content:center;gap:8px;min-height:44px;padding:0 8px;border:1.5px solid var(--input);background:transparent;color:var(--text);border-radius:12px;font-weight:600}
.mutebtn.cutall{border:2px solid var(--accent);color:var(--accent);box-shadow:0 0 12px rgba(255,46,154,.22)}
.btn.danger.mutebtn[aria-pressed=true]{background:var(--danger);border-color:var(--danger);color:var(--on-accent);box-shadow:0 0 14px rgba(255,107,107,.5)}
.chan .fxh{margin:2px 0 0;font-size:12px;color:var(--muted);font-weight:600}
.chan .fx{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:6px}
.chan .fx .btn{flex:none;min-height:44px;text-align:center;border-radius:12px;background:transparent;border:1px solid var(--input);color:var(--text);font-weight:400}
.chan .fx .btn.on{background:rgba(33,230,209,.12);color:var(--cyan);border:1.5px solid var(--cyan);box-shadow:0 0 10px rgba(33,230,209,.3);font-weight:600}
.chan .fx .btn.on::before{display:none}
.chan summary{color:var(--violet)}
/* bloc Sorties */
.dock{width:276px;margin:16px 16px 16px 0;height:calc(100vh - 96px);top:80px;padding:0;background:rgba(23,18,40,.6);border:1px solid var(--border);border-radius:18px;display:flex;flex-direction:column;overflow-y:auto}
.dockhead{padding:16px 18px;margin:0;border-bottom:1px solid var(--border)}
.dockhead h2{font-size:17px;letter-spacing:.06em;text-transform:uppercase;font-weight:600}
.dockbody{order:2;padding:14px}
.dockhint{order:3;padding:0 18px 14px;margin:0;font-size:11px;line-height:15px}
.dockmeters{gap:0;margin-bottom:14px}
.dockcol{width:50%;gap:10px;border-left:1px solid var(--border)}.dockcol:first-child{border-left:0}
.dockcol h3{display:flex;flex-direction:column;align-items:center;gap:4px;font-size:16px;line-height:22px;font-weight:600;color:var(--text)}
.dockmw{height:200px;justify-content:center;gap:6px}
.dockmw .vm{width:20px;height:200px;flex:0 0 20px;margin:0;--vh:198px}
.dockmw .scale{width:30px;flex:0 0 30px}
.db.pill{background:var(--bg);border:1px solid var(--border);border-radius:999px;padding:2px 10px;font-size:12px;white-space:nowrap}
.dockbody .card{background:none;border:0;padding:0;margin:0}
.dockbody .volcard{border-top:1px solid var(--border);padding-top:12px;margin-top:12px}
.dockbody .row{grid-template-columns:minmax(0,1fr) 52px;margin-top:4px}
.btn.limbtn,.btn.limbtn[aria-pressed=true],.btn.limbtn.on{border:0;background:none;color:var(--text);font-weight:500;font-size:15px;display:flex;justify-content:center;align-items:center;gap:8px;margin-bottom:2px}
.btn.limbtn::before,.btn.limbtn.on::before{content:"";display:inline-block;width:10px;height:10px;margin:0;border-radius:50%;background:var(--muted)}
.btn.limbtn[aria-pressed=true]::before{background:var(--ok);box-shadow:0 0 8px var(--ok)}
/* soundboard */
.padtools{justify-content:flex-end;margin-bottom:14px}
.btn.stopall{display:inline-flex;align-items:center;gap:10px;min-height:48px;padding:0 22px;border:2px solid var(--accent);background:transparent;color:var(--accent);border-radius:12px;font-weight:600;font-size:15px;box-shadow:0 0 12px rgba(255,46,154,.22)}
.stopall .sq{width:16px;height:16px;border-radius:3px;background:var(--accent)}
.pads{grid-template-columns:repeat(auto-fill,minmax(250px,1fr));gap:14px}
.pad{--pc:var(--accent);padding:14px;gap:12px;border-radius:16px;border:1.5px solid var(--border);background:rgba(23,18,40,.6)}
.pad.c1{--pc:var(--cyan)}.pad.c2{--pc:#8B7BFF}
.pad.routed{border-color:var(--pc);box-shadow:0 0 12px color-mix(in srgb,var(--pc) 35%,transparent)}
.pad.playing{background:color-mix(in srgb,var(--pc) 16%,var(--surface));box-shadow:0 0 24px color-mix(in srgb,var(--pc) 65%,transparent)}
.pad .go,.pad.playing .go{display:flex;align-items:center;gap:14px;min-height:60px;padding:0;border:0;border-radius:10px;background:none;box-shadow:none;color:var(--text);text-align:left}
.pad .go:hover{border:0}
.pad .go .ini{flex:0 0 52px;width:52px;height:52px;border-radius:50%;display:flex;align-items:center;justify-content:center;font-size:22px;font-weight:700;background:var(--pc);color:#12060D}
.pad.c2 .go .ini{color:#fff;background:#6B5CF0}
.pad .go .nm{min-width:0}.pad .go b{font-size:17px;line-height:24px}
.pad .go .dur,.pad.playing .go span.dur{display:block;font-size:15px;line-height:22px;color:var(--muted)}
.pad.playing .go span.dur{color:var(--text)}
.pad .dest{gap:10px}
.btn.sw,.btn.sw[aria-pressed=true],.btn.sw.on{flex:1;min-height:76px;display:grid;grid-template-columns:auto 1fr;grid-template-rows:auto auto;align-items:center;gap:8px 8px;padding:10px 12px;text-align:left;border:1px solid var(--border);border-radius:12px;background:rgba(13,10,24,.55);color:var(--muted);font-size:14px;font-weight:400}
.btn.sw svg{color:var(--violet)}
.btn.sw[aria-pressed=true]{color:var(--text)}
.btn.sw::before,.btn.sw.on::before{content:none;display:none}
.btn.sw::after{content:"";grid-column:1/-1;width:44px;height:22px;border-radius:11px;background:radial-gradient(circle at 11px 50%,#C8C2DC 0 8px,transparent 9px),#3A3158}
.btn.sw[aria-pressed=true]::after{background:radial-gradient(circle at 33px 50%,#fff 0 8px,transparent 9px),var(--pc);box-shadow:0 0 10px color-mix(in srgb,var(--pc) 60%,transparent)}
/* page Sources */
.autobox{border:0;padding:0;margin:0 0 14px;background:none}
#auto-toggle,#auto-toggle[aria-pressed=true],#auto-toggle.on{display:flex;align-items:center;gap:16px;min-height:48px;padding:0;border:0;background:none;color:var(--text);font-size:18px;font-weight:500}
#auto-toggle::before,#auto-toggle.on::before{content:"";display:block;flex:0 0 56px;width:56px;height:30px;margin:0;border-radius:15px;background:radial-gradient(circle at 15px 50%,#C8C2DC 0 11px,transparent 12px),#3A3158}
#auto-toggle[aria-pressed=true]::before{background:radial-gradient(circle at 41px 50%,#fff 0 11px,transparent 12px),linear-gradient(90deg,#FF2E9A,#FF5CB8);box-shadow:0 0 14px rgba(255,46,154,.6)}
.modes{width:100%;max-width:none;margin:0 0 16px;gap:28px;padding:0;border:0;border-bottom:1px solid var(--border);border-radius:0;background:none}
.modes .btn,.modes .btn[aria-pressed=true]{min-height:50px;padding:0 24px;border:0;border-bottom:3px solid transparent;border-radius:0;background:none;color:var(--muted);font-size:18px;margin-bottom:-1px}
.modes .btn[aria-pressed=true]{color:var(--accent);border-bottom-color:var(--accent);font-weight:600}
.twocol{display:grid;grid-template-columns:repeat(auto-fit,minmax(400px,1fr));gap:20px;align-items:start}
.addrow{background:rgba(13,10,24,.55);border:1px solid var(--border);border-radius:14px;padding:12px 16px;margin-bottom:12px}
.addrow .who{gap:16px}.addrow b{font-size:17px;line-height:24px}
.addrow small{font-size:15px;line-height:22px;margin-top:2px}
.addrow small::before{content:"";display:inline-block;width:10px;height:10px;border-radius:50%;background:#6E6490;margin-right:9px}
.addrow small.live{color:var(--ok)}.addrow small.live::before{background:var(--ok);box-shadow:0 0 8px var(--ok)}
.addrow .btn{min-height:44px;padding:0 22px;border:2px solid var(--accent);background:none;color:var(--accent);border-radius:10px;font-size:15px}
.addrow .btn:disabled{border-color:var(--border);color:var(--muted);opacity:1}
.addrow .btn:hover{border-color:var(--accent);box-shadow:0 0 10px rgba(255,46,154,.4)}
.arow .addact .btn{min-height:44px}
.arow-main{flex:1;min-width:0}.arow-meter{display:flex;align-items:center;gap:14px;margin-top:6px}
.arow-meter .db{min-width:56px;text-align:right;font-size:14px;font-weight:500;color:var(--text)}
.hm{position:relative;flex:1;height:12px;border-radius:6px;overflow:hidden;background:linear-gradient(to right,#21E6D1,#7AA2FF 45%,#B58CFF 65%,#FF2E9A)}
.hm i{position:absolute;right:0;top:0;bottom:0;width:100%;background:#120D20;transition:width 60ms linear}
.hm::after{content:"";position:absolute;inset:0;pointer-events:none;background:repeating-linear-gradient(to right,transparent 0 9px,#120D20 9px 12px)}
#sec-obs,#sec-vst{margin-top:8px}
@media (max-width:1100px){.dock{margin:0 0 0 0;border-radius:0;border:0;border-top:1px solid var(--border);width:auto;height:auto;position:static}.dockcol{width:auto;flex:1}}
@media (max-width:640px){.ptitle{font-size:28px;line-height:34px}.chan{width:auto}.twocol{grid-template-columns:minmax(0,1fr)}.addrow{flex-wrap:wrap}}
/* rail large : icône + texte à côté */
@media (min-width:1200px){
.shell{grid-template-columns:232px minmax(0,1fr) auto}
.rail{padding:16px 12px;gap:6px}
.rb{position:relative;flex-direction:row;justify-content:flex-start;gap:18px;min-height:56px;padding:0 18px;font-size:17px;line-height:24px;font-weight:500;border-radius:14px;border-color:transparent}
.rb svg{width:28px;height:28px}
.rb[aria-current=page]{color:var(--accent);background:linear-gradient(90deg,rgba(255,46,154,.28),rgba(255,46,154,.07));border-color:transparent;box-shadow:none}
.rb[aria-current=page]::before{content:"";position:absolute;left:-12px;top:6px;bottom:6px;width:5px;border-radius:0 4px 4px 0;background:var(--accent);box-shadow:0 0 12px var(--accent)}
}

/* retouches après les premières captures */
.menu{left:0;right:auto}
.rm svg{display:none}
.chan .cardhead{flex-direction:row;align-items:center;gap:6px}
.chan .acts{flex-direction:column;gap:0;justify-content:center}
.chan .btn.rm{position:relative;display:flex;align-items:center;justify-content:center;width:28px;min-height:24px;height:24px;padding:0;text-decoration:none;border-radius:6px}
.chan .rm svg{display:block}
.chan .rm .t{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0);white-space:nowrap}
.chan .btn.rm:hover{background:var(--surface);color:var(--text)}
.chan{width:264px;padding:14px}
.chan .fcol{width:82px}.chan .fcol.metcol{width:56px}
.chan .vf{width:44px}
.dock{width:252px}
@media (min-width:1200px){.shell{grid-template-columns:216px minmax(0,1fr) auto}}
.appico.ph{font-size:20px;line-height:28px}
.appico:not(.ph):not(.dev){background:var(--bg);border:1px solid var(--border)}
.phead{flex-wrap:wrap}
.phead .btn{white-space:nowrap}
input[type=range]::-webkit-slider-runnable-track{background:linear-gradient(to right,var(--accent) var(--p),#3A3158 var(--p))}

.chan .chbody{align-items:flex-start}
.strip .appico{width:32px;height:32px;font-size:15px;line-height:20px}.strip .appico img{width:22px;height:22px}.strip .appico.dev svg{width:16px;height:16px}
@media (max-width:640px){.rail{top:auto;height:auto}.top{padding:8px 12px}}
@media (max-width:640px){.chan{width:auto}.chan .fcol{width:auto;flex:1 1 0}.chan .fcol.metcol{flex:0 0 56px}.chan .vf{width:100%}.chan .metwrap .scale{width:34px}}
.pad .go .ini{font-style:normal}
.chan .row{grid-template-columns:86px minmax(0,1fr) 52px;gap:6px}.chan .row>span:last-child:empty{display:none}

/* ===== fidélité 2 : Stream, Santé, Réglages ===== */
.av{flex:0 0 auto;width:34px;height:34px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;font-style:normal;font-weight:700;font-size:16px;color:#fff;background:#4B4DEB}
.av::before{content:attr(data-l)}.av.big{width:44px;height:44px;font-size:20px}
.av.pc0{background:#12B886;color:#04201C}.av.pc1{background:#4B4DEB}.av.pc2{background:#9B5CF6}.av.pc3{background:#14B8D4;color:#04201C}.av.pc4{background:#F0328F}
.btn.pinkout{background:transparent;border:1.5px solid var(--accent);color:var(--accent);border-radius:12px;min-height:44px;padding:0 18px;font-weight:500;display:inline-flex;align-items:center;justify-content:center;gap:10px}
.btn.pinkout:hover{background:rgba(255,46,154,.12);box-shadow:0 0 14px rgba(255,46,154,.35)}.btn.pinkout.wide{width:100%}
.btn.pinkout.on::before{display:none}
/* Stream */
.stage main>section.obs{background:none;border:0;padding:0}.obs .panel{padding:20px 24px}
.obs table.obstab{width:100%;border-collapse:separate;border-spacing:0;margin:0 0 8px}
.obs table.obstab thead th{color:var(--muted);font-size:13px;padding:6px 10px 10px;border-bottom:1px solid var(--border)}
.obs table.obstab td{padding:10px;border-bottom:1px solid var(--border);vertical-align:middle;font-size:14px}.obs table.obstab tr:last-child td{border-bottom:0}
.obs table.obstab td:first-child{min-width:150px}.obs table.obstab .otn{display:flex;align-items:center;gap:10px}.obs table.obstab .otn .av{width:30px;height:30px;font-size:14px}
.obs table.obstab td.st::before{content:"";display:inline-block;width:9px;height:9px;border-radius:50%;background:var(--ok);box-shadow:0 0 8px var(--ok);margin-right:8px}.obs table.obstab td.st.off::before{background:var(--muted);box-shadow:none}
@media (max-width:640px){.obs table.obstab,.obs table.obstab tbody,.obs table.obstab tr,.obs table.obstab td{display:block;width:100%}.obs table.obstab thead{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}.obs table.obstab tr{padding:8px 0;border-bottom:1px solid var(--border)}.obs table.obstab tr:last-child{border-bottom:0}.obs table.obstab td{border:0;padding:3px 4px}.obs table.obstab td:first-child{min-width:0}.obs .panel{padding:16px}}
/* Santé */
.stage .health{display:grid;grid-template-columns:minmax(0,1fr) 340px;gap:20px;align-items:start;background:none;border:0;padding:0}
.stage .health .verdict{display:flex;align-items:center;gap:16px;margin:0 0 18px;padding:18px 22px;border-radius:18px;border:1.5px solid var(--border);background:rgba(23,18,40,.55);font-size:22px;line-height:30px;font-weight:700}
.stage .health .verdict::before{content:"…";flex:0 0 auto;width:44px;height:44px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;border:2px solid currentColor;font-size:24px;line-height:1}
.stage .health .verdict.ok{border-color:var(--ok);background:rgba(61,220,151,.1);box-shadow:0 0 22px rgba(61,220,151,.18)}.stage .health .verdict.ok::before{content:"✓"}
.stage .health .verdict.warn{border-color:var(--warn);background:rgba(255,194,71,.08);color:var(--warn)}.stage .health .verdict.warn::before{content:"!"}
.stage .health .verdict.bad{border-color:var(--danger);background:rgba(255,107,107,.08)}.stage .health .verdict.bad::before{content:"×"}
.stage .health .sub2,.stage .gauge .sub2{font-size:20px;line-height:28px;font-weight:700;margin:0 0 8px}
.health .hl{font-size:13px;color:var(--muted)}
.health details:first-of-type>summary{font-size:20px;line-height:28px;font-weight:700;color:var(--text)}.health details{margin-top:10px;border:1px solid var(--border);border-radius:14px;padding:6px 14px 10px;background:rgba(23,18,40,.45)}.health summary{cursor:pointer;min-height:36px;display:flex;align-items:center;font-size:14px}
.health table{width:100%;font-size:14px;line-height:20px;border-collapse:separate;border-spacing:0}
.health thead th{color:var(--muted);font-size:13px;padding:6px 10px;border-bottom:1px solid var(--border)}
.health td,.health th{padding:8px 10px}.health tbody tr:not(:last-child)>*{border-bottom:1px solid var(--border)}
.health table.stages tbody{counter-reset:st}.health table.stages tbody th{display:flex;align-items:center;gap:12px}
.health table.stages tbody th::before{counter-increment:st;content:counter(st);flex:0 0 auto;width:26px;height:26px;border-radius:50%;background:rgba(123,47,247,.35);border:1px solid var(--violet);color:var(--text);display:inline-flex;align-items:center;justify-content:center;font-size:13px;font-weight:700}
.health td.n.worst{color:var(--warn);font-weight:700}
.health .tools{margin-top:16px;gap:12px}.health .tools .btn{border-radius:12px;min-height:44px;padding:0 18px}
.health .tools .btn:not(.pinkout){background:transparent;border:1.5px solid var(--input)}
.hright{position:sticky;top:84px}
.gauge .garc{position:relative;margin:6px auto 0;max-width:260px}.gauge svg{display:block;overflow:visible}
.gauge .gtrack,.gauge .gfill{fill:none;stroke-width:14;stroke-linecap:round}.gauge .gtrack{stroke:var(--border)}
.gauge .gfill{stroke:var(--ok);filter:drop-shadow(0 0 6px currentColor);color:var(--ok);transition:stroke-dasharray .3s}.gauge .gfill.warn{stroke:var(--warn);color:var(--warn)}.gauge .gfill.bad{stroke:var(--danger);color:var(--danger)}.gauge .gfill.wait{stroke:var(--muted);color:var(--muted)}
.gauge .gtxt{position:absolute;left:0;right:0;bottom:6px;display:flex;flex-direction:column;align-items:center}.gauge .gval{font-size:30px;line-height:36px;font-weight:700}.gauge .gcap{color:var(--muted);font-size:13px}
.gauge .gpillrow{display:flex;justify-content:center;margin:10px 0}.gauge .gpill{padding:4px 16px;border-radius:999px;border:1.5px solid var(--ok);color:var(--ok);font-size:14px;font-weight:600;background:rgba(61,220,151,.1)}
.gauge .gpill.warn{border-color:var(--warn);color:var(--warn);background:rgba(255,194,71,.1)}.gauge .gpill.bad{border-color:var(--danger);color:var(--danger);background:rgba(255,107,107,.1)}.gauge .gpill.wait{border-color:var(--input);color:var(--muted);background:none}
.gauge .gsub{text-align:center}
@media (max-width:1100px){.stage .health{grid-template-columns:minmax(0,1fr)}.hright{position:static}}
/* Réglages */
#set-body{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:20px;align-items:start}
.setp.wide{grid-column:1/-1}
.sethead{display:flex;align-items:center;gap:16px;margin-bottom:16px}.sethead h3{margin:0;font-size:26px;line-height:32px;font-weight:700}
.sico{width:60px;height:60px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;border:1.5px solid var(--accent);color:var(--accent);box-shadow:0 0 14px rgba(255,46,154,.3)}
.sico.violet{border-color:var(--violet);color:var(--violet);box-shadow:0 0 14px rgba(181,140,255,.3)}.sico.cyan{border-color:var(--cyan);color:var(--cyan);box-shadow:0 0 14px rgba(33,230,209,.3)}
.sico svg{width:30px;height:30px}
.flds{margin:0 0 12px;display:grid;gap:14px}.fld dt{color:var(--muted);font-size:14px;margin:0 0 6px}
.fld dd{margin:0;min-height:48px;display:flex;align-items:center;padding:0 16px;border-radius:12px;border:1px solid var(--border);background:rgba(13,10,24,.7);font-size:15px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.decks{display:grid;gap:12px}.deckrow{display:flex;align-items:center;gap:16px;padding:14px 16px;border:1px solid var(--border);border-radius:14px;background:rgba(13,10,24,.5)}
.deckrow b{display:block;font-size:17px;font-weight:600}.deckrow small{display:flex;align-items:center;gap:8px;color:var(--muted);font-size:14px;line-height:20px;margin-top:2px}
.deckrow small::before{content:"";width:9px;height:9px;border-radius:50%;background:var(--muted);flex:0 0 auto}.deckrow small.ok{color:var(--ok)}.deckrow small.ok::before{background:var(--ok);box-shadow:0 0 8px var(--ok)}
@media (max-width:900px){#set-body{grid-template-columns:minmax(0,1fr)}}

/* ===== page Voix : chaîne de modules ===== */
#page-voix>*{grid-column:1/-1}
.vtabs{display:flex;gap:6px;border-bottom:1px solid var(--border);margin:0 0 22px;flex-wrap:wrap}
.vtab{background:none;border:0;border-bottom:3px solid transparent;color:var(--text);font:inherit;font-size:17px;padding:12px 20px;min-height:48px;cursor:pointer;margin-bottom:-1px}
.vtab:hover{color:var(--accent)}.vtab[aria-selected="true"]{color:var(--accent);border-bottom-color:var(--accent);text-shadow:0 0 14px rgba(255,46,154,.5)}
.vchain{display:flex;flex-direction:column;gap:30px;max-width:980px}
.vmod,.vmodsec{position:relative;border:1px solid var(--border);border-radius:16px;background:rgba(23,18,40,.72)}
.vmod{display:grid;grid-template-columns:minmax(180px,200px) minmax(0,1fr) auto;align-items:center;gap:8px 20px;padding:14px 22px}
.vmod:not(:last-child)::after,.vmodsec:not(:last-child)::after{content:"";position:absolute;left:50%;bottom:-23px;width:2px;height:12px;background:var(--accent);transform:translateX(-50%);box-shadow:0 0 6px rgba(255,46,154,.6)}
.vmod:not(:last-child)::before,.vmodsec:not(:last-child)::before{content:"";position:absolute;left:50%;bottom:-23px;width:8px;height:8px;border-right:2px solid var(--accent);border-bottom:2px solid var(--accent);transform:translate(-50%,2px) rotate(45deg) translateY(-1px);margin-top:0;top:auto}
.vmod:not(:last-child)::before,.vmodsec:not(:last-child)::before{bottom:-22px}
.vchain:not([data-tab="chain"]) .vmod::before,.vchain:not([data-tab="chain"]) .vmod::after,.vchain:not([data-tab="chain"]) .vmodsec::before,.vchain:not([data-tab="chain"]) .vmodsec::after{display:none}
.vchain:not([data-tab="chain"]){gap:16px}
.vchain[data-tab="chain"] .vmod:not([data-in~="chain"]),.vchain[data-tab="voice"] .vmod:not([data-in~="voice"]),.vchain[data-tab="amb"] .vmod:not([data-in~="amb"]),.vchain[data-tab="vst"] .vmod{display:none}
.vchain[data-tab="voice"] .vmodsec,.vchain[data-tab="amb"] .vmodsec{display:none}
.vhead{display:flex;align-items:center;gap:12px;min-width:0}
.vico{flex:0 0 auto;width:54px;height:54px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;border:2px solid var(--accent);color:var(--accent);box-shadow:0 0 14px rgba(255,46,154,.3)}
.t-cyan .vico{border-color:var(--cyan);color:var(--cyan);box-shadow:0 0 14px rgba(33,230,209,.3)}.t-violet .vico{border-color:var(--violet);color:var(--violet);box-shadow:0 0 14px rgba(181,140,255,.3)}.t-blue .vico{border-color:#5AA9FF;color:#5AA9FF;box-shadow:0 0 14px rgba(90,169,255,.3)}
.vtitle{min-width:0}.vtitle h3{margin:0;font-size:18px;line-height:24px;font-weight:600}.vtitle small{display:block;color:var(--muted);font-size:13px;line-height:18px}
.vknobs{display:flex;align-items:center;justify-content:space-around;gap:10px 14px;flex-wrap:wrap;min-width:0}
.btn.marche{display:inline-flex;align-items:center;gap:8px;min-height:44px;padding:0 16px;border-radius:12px;background:transparent;border:1.5px solid var(--input);color:var(--muted)}
.btn.marche.on{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1);box-shadow:0 0 14px rgba(33,230,209,.35)}.btn.marche::before{display:none}
.knob{position:relative;display:flex;flex-direction:column;align-items:center;gap:2px;width:78px;touch-action:none;cursor:ns-resize;user-select:none;-webkit-user-select:none}
.kdial{position:relative;width:64px;height:64px}.kdial svg{width:64px;height:64px;display:block;overflow:visible}
.kdial input{position:absolute;inset:0;width:100%;height:100%;margin:0;opacity:0;pointer-events:none}
.ktrack,.kfill{fill:none;stroke-width:5;stroke-linecap:round}.ktrack{stroke:var(--border)}.kfill{stroke:var(--accent);filter:drop-shadow(0 0 4px currentColor);color:var(--accent)}
.knob.cyan .kfill{stroke:var(--cyan);color:var(--cyan)}.knob.violet .kfill{stroke:var(--violet);color:var(--violet)}
.kface{fill:var(--surface2);stroke:var(--border)}.ktick{stroke:var(--text);stroke-width:3;stroke-linecap:round}
.knob:focus-within .kface{stroke:var(--accent);stroke-width:2.5}.knob:focus-within{outline:2px solid var(--accent);outline-offset:3px;border-radius:12px}
.kl{font-size:13px;line-height:16px;color:var(--muted);text-align:center}.kv{font-size:14px;line-height:18px;font-weight:600;text-align:center}
.eqwrap{width:150px;max-width:100%}.eqc{display:block;width:100%;border:1px solid var(--border);border-radius:8px;background:rgba(13,10,24,.7)}.eqgrid{stroke:var(--border);stroke-width:1;fill:none}.eqline{stroke:var(--violet);stroke-width:2.5;fill:none;filter:drop-shadow(0 0 4px var(--violet))}.eqdot{fill:var(--cyan);stroke:var(--text);stroke-width:1.5}
.vpre{grid-column:1/-1;display:none;gap:8px;flex-wrap:wrap}
.vchain[data-tab="voice"] .vpre[data-pre="voice"],.vchain[data-tab="amb"] .vpre[data-pre="echo"],.vchain[data-tab="amb"] .vpre[data-pre="room"]{display:flex}
.btn.chip{border-radius:999px;min-height:40px;padding:0 16px;background:transparent;border:1.5px solid var(--input);color:var(--text)}.btn.chip.on{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1)}.btn.chip::before{display:none}
.vmodsec{padding:14px 22px}.vmodsec>h2.sub{font-size:20px;line-height:26px;margin:0 0 6px}
@media (max-width:760px){.vmod{grid-template-columns:minmax(0,1fr) auto}.vknobs{grid-column:1/-1;order:3}.knob{width:76px}.vico{width:48px;height:48px}.vico svg{width:24px;height:24px}}

/* ===== Vue Avancée : même look que le Mixeur ===== */
.strip{border-radius:16px;background:linear-gradient(180deg,rgba(33,26,56,.9),rgba(23,18,40,.9));padding:14px}
.strip .mini .btn.danger{width:100%;min-height:40px;border-radius:12px;background:transparent;border:1.5px solid var(--input);color:var(--text)}
.strip .mini .btn.danger[aria-pressed="true"]{border-color:var(--danger);color:var(--danger);background:rgba(255,107,107,.12)}
.strip .mini{display:flex;gap:6px}
.matrix{max-width:560px;border-collapse:separate;border-spacing:0}.matrix th[scope="row"]{color:var(--text);font-size:14px}
.matrix .btn{min-height:40px;border-radius:12px;background:transparent;border:1.5px solid var(--input);color:var(--muted)}
.matrix .btn.on{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1);box-shadow:0 0 12px rgba(33,230,209,.3)}
@media (prefers-reduced-motion:reduce){.meter i{transition:none}}

/* ---- v0.26 : curseur unique en dB (−60 → 0 → +60), menu ⋮, Vue Avancée visuelle ---- */
.mw2{height:260px}.mw2 .scale{width:34px;flex:0 0 34px}.scale span.boost{color:var(--violet)}
.chan .metwrap .vm.vm2,.vm.vm2{width:16px;flex:0 0 16px;height:238px;margin:11px 0;--vh:236px;position:relative}
.vm2::before{content:"";position:absolute;left:0;right:0;top:0;height:33.3%;background:rgba(181,140,255,.14);border-bottom:1px dashed rgba(181,140,255,.5);pointer-events:none}
.vm2 i{position:relative}
.vf.vf2{position:relative;width:48px;height:260px}
.vf2 .tick{position:absolute;left:1px;width:7px;height:1px;background:var(--muted);opacity:.55;transform:translateY(-.5px);pointer-events:none}
.vf2 .tick.z{width:12px;height:2px;opacity:1;background:var(--cyan);box-shadow:0 0 6px rgba(33,230,209,.7)}
.vf.vf2 input{position:absolute;left:50%;top:50%;width:260px;height:48px;margin:0;transform:translate(-50%,-50%) rotate(-90deg);background:none}
.vf2 input::-webkit-slider-runnable-track{height:8px;border-radius:4px;background:linear-gradient(to right,var(--accent) var(--p),#241C3A var(--p));box-shadow:0 0 8px rgba(255,46,154,.4)}
.vf2 input::-webkit-slider-thumb{-webkit-appearance:none;appearance:none;width:22px;height:40px;margin-top:-16px;border:0;border-radius:7px;background:linear-gradient(90deg,transparent 9px,rgba(18,6,13,.55) 9px,rgba(18,6,13,.55) 12px,transparent 12px) center/100% 16px no-repeat,linear-gradient(90deg,#FF6BC0,#FF2E9A);box-shadow:0 0 12px rgba(255,46,154,.7)}
.vf2 input::-moz-range-thumb{width:22px;height:40px;border:0;border-radius:7px;background:#FF4FB0}
.chan .fcol{width:78px}.chan .fcol.metcol{width:56px}.chan .fcol .db{white-space:nowrap}
.kebabwrap{position:relative;flex:0 0 auto}
.btn.kebab{width:40px;min-height:40px;height:40px;padding:0;border-radius:10px;background:var(--surface2);border:1px solid var(--input);color:var(--text);display:flex;align-items:center;justify-content:center}
.btn.kebab:hover,.btn.kebab[aria-expanded=true]{color:var(--text);border-color:var(--input)}
.popmenu{position:absolute;right:0;top:44px;z-index:30;min-width:170px;background:var(--surface2);border:1px solid var(--input);border-radius:12px;padding:6px;display:flex;flex-direction:column;gap:2px;box-shadow:0 8px 24px rgba(0,0,0,.5)}
.kebabwrap .popmenu .btn.rm{position:static;width:100%;height:auto;min-height:44px;padding:0 12px;justify-content:flex-start;gap:10px;text-decoration:none;color:var(--text);border:0;background:none;border-radius:8px;font-size:14px}
.kebabwrap .popmenu .btn.rm:hover{background:var(--surface)}
.kebabwrap .popmenu .rm .t{position:static;width:auto;height:auto;clip:auto;overflow:visible}
.cutall{margin-top:6px}
.chan2{width:236px;padding:14px;border-radius:18px}
.chan2 .cardhead{flex-direction:row;align-items:center;gap:6px}
.chan2 .who{flex:1;min-width:0;gap:10px}
.chan2 .who h3{flex:1;min-width:0;background:var(--bg);border:1px solid var(--border);border-radius:12px;padding:8px 10px;font-size:14px;line-height:20px}
.chan2 .kind{display:none}
.chan2 .faders{gap:4px;align-items:flex-start}
.chan2 .fcol{width:70px}.chan2 .fcol.metcol{width:52px}
.chan2 .fcol .lab{min-height:18px;display:flex;align-items:flex-end;justify-content:center}
.chan2 .fcol .db{background:var(--bg);border:1px solid var(--border);border-radius:999px;padding:1px 8px;font-size:12px;white-space:nowrap}
.chan2 .metcol .db{border:0;background:none;color:var(--muted);padding:0}
.chan2 .mutes{grid-template-columns:1fr}
.chan2 .mutebtn{min-height:40px;border-radius:12px;font-size:13px;border:1.5px solid var(--input);color:var(--text);background:transparent}
.chan2 .mutebtn[aria-pressed=true]{border-color:var(--danger);color:var(--danger);background:rgba(255,107,107,.12)}
.eqbtn{display:flex;flex-direction:column;gap:2px;width:100%;padding:6px 8px 4px;border:1px solid var(--border);border-radius:12px;background:var(--bg);color:var(--muted);cursor:pointer;text-align:left;min-height:48px}
.eqbtn:hover{border-color:var(--input)}.eqbtn .eqlab{font-size:11px;line-height:14px}
.eqmini{display:block;width:100%;height:46px}.eqmini .eqgrid{stroke:var(--border);stroke-width:1;fill:none}
.eqmini .eqline{stroke:var(--cyan);stroke-width:2;fill:none;filter:drop-shadow(0 0 3px rgba(33,230,209,.6))}.eqmini .eqdot{fill:var(--accent)}
.eqmini.off .eqline{stroke:var(--input);stroke-dasharray:4 3;filter:none}.eqmini.off .eqdot{fill:var(--input)}
.eqdrawer{margin-top:12px;padding:14px;border:1px solid var(--violet);border-radius:16px;background:rgba(23,18,40,.8)}.eqdhead{display:flex;justify-content:space-between;align-items:center;gap:8px;margin-bottom:8px}.eqdhead h3{margin:0;font-size:16px}
.fxcard h3{margin:0 0 10px}
.fxflow{list-style:none;margin:0 0 8px;padding:0;display:flex;flex-wrap:wrap;align-items:center;gap:6px 0}
.fxnode{display:flex;align-items:center}
.fxnode:not(:last-child)::after{content:"";width:22px;height:2px;margin:0 2px;background:var(--accent);box-shadow:0 0 6px rgba(255,46,154,.6);flex:0 0 auto;position:relative}
.fxnode.end span{display:flex;align-items:center;justify-content:center;min-height:44px;padding:0 14px;border:1px solid var(--border);border-radius:999px;background:var(--bg);color:var(--muted);font-weight:600;font-size:13px}
.fxcell{display:flex;flex-direction:column;align-items:center;gap:4px;width:112px}.fxsub{font-size:10px;line-height:12px;color:var(--muted);text-align:center}
.fxchip{width:112px;min-height:76px;padding:10px 6px;border-radius:14px;border:1.5px solid var(--input);background:transparent;color:var(--muted);display:flex;flex-direction:column;align-items:center;gap:4px;cursor:pointer;text-align:center;font:inherit}
.fxchip b{font-size:12px;line-height:15px;color:var(--text)}.fxchip .fxico{display:flex}
.fxchip:hover{border-color:var(--text)}
.fxchip.on{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1);box-shadow:0 0 12px rgba(33,230,209,.35)}
.fxnode.pink .fxchip.on{border-color:var(--accent);color:var(--accent);background:rgba(255,46,154,.1);box-shadow:0 0 12px rgba(255,46,154,.35)}
.fxnode.violet .fxchip.on{border-color:var(--violet);color:var(--violet);background:rgba(181,140,255,.1);box-shadow:0 0 12px rgba(181,140,255,.35)}
.fxchip:not(.on) b{color:var(--muted)}
@media (max-width:640px){.chan2{width:auto;flex:1 1 220px}.fxchip,.fxcell{width:96px}.fxnode:not(:last-child)::after{width:10px}}

.settabs{display:flex;gap:6px;flex-wrap:wrap;margin:0 0 16px;border-bottom:1px solid var(--border);padding-bottom:10px}
.btn.settab{min-height:44px;padding:0 18px;border-radius:12px;background:transparent;border:1px solid transparent;color:var(--muted);font-size:15px}
.btn.settab[aria-selected=true]{color:var(--accent);border-color:var(--accent);background:rgba(255,46,154,.1);box-shadow:0 0 12px rgba(255,46,154,.3)}
.setsel,.setnum{min-height:48px;width:100%;background:rgba(13,10,24,.7);color:var(--text);border:1px solid var(--input);border-radius:12px;padding:0 14px;font:inherit;font-size:15px}.setnum{width:110px}
.fldl{display:block;color:var(--muted);font-size:14px;margin:0 0 6px}
.btnrow{display:flex;gap:10px;flex-wrap:wrap;align-items:center}
.swrow{display:flex;justify-content:space-between;align-items:center;gap:16px;padding:14px 0;border-top:1px solid var(--border)}.swrow b{display:block;font-size:16px}.swrow small{display:block;color:var(--muted);font-size:13px;line-height:18px;margin-top:2px}
.btn.tgl{position:relative;flex:0 0 auto;width:56px;min-height:32px;height:32px;padding:0;border-radius:16px;border:1.5px solid var(--input);background:transparent}
.btn.tgl .knob{position:absolute;top:3px;left:3px;width:22px;height:22px;border-radius:50%;background:var(--muted);transition:left .12s}
.btn.tgl[aria-checked=true]{border-color:var(--cyan);background:rgba(33,230,209,.15)}.btn.tgl[aria-checked=true] .knob{left:27px;background:var(--cyan);box-shadow:0 0 8px rgba(33,230,209,.7)}
.quit{margin-top:14px;padding-top:14px;border-top:1px solid var(--border)}
.btn.quitbtn{display:inline-flex;align-items:center;gap:10px;min-height:48px;padding:0 20px;border-radius:12px;border:1.5px solid var(--danger);color:var(--danger);background:rgba(255,107,107,.08)}
.btn.quitbtn:hover{background:rgba(255,107,107,.2)}
.calm *{transition:none!important;animation:none!important}
.bye{position:fixed;inset:0;z-index:100;background:rgba(13,10,24,.96);display:flex;flex-direction:column;align-items:center;justify-content:center;gap:10px;padding:24px;text-align:center}.bye h2{margin:0;font-size:28px}.bye p{max-width:440px;color:var(--muted);margin:0}

.btn.primary{background:var(--accent);color:var(--on-accent,#12060D);border:0;min-height:48px;padding:0 22px;border-radius:12px;font-weight:700;box-shadow:0 0 14px rgba(255,46,154,.5)}.btn.primary:disabled{opacity:.4;box-shadow:none;cursor:not-allowed}
#set-body{display:block}.setpanel{max-width:760px}.setpanel .setp{margin:0}.setpanel .setp+.setp{margin-top:14px}.hkrow{display:flex;align-items:center;gap:12px;padding:12px 0;border-top:1px solid var(--border)}.hkname{flex:1;min-width:0}.hkname b{display:block;font-size:16px;overflow-wrap:anywhere}.hkname small{display:block;color:var(--muted);font-size:13px;line-height:18px;margin-top:2px}.hkname small.hkbad{color:var(--warn,#ffb454)}.btn.hkkey{min-width:220px;min-height:44px;width:auto}.btn.hkkey.set{color:var(--cyan);border-color:var(--cyan);font-weight:700}.btn.hkkey.listening{color:var(--accent);border-color:var(--accent);box-shadow:0 0 12px rgba(255,46,154,.45)}.btn.hkdel{width:44px;min-width:44px;min-height:44px;padding:0}.btn.hkdel.ghost{visibility:hidden}.hkcat>summary,.hksub>summary{display:flex;align-items:center;gap:10px;min-height:44px;cursor:pointer;list-style:none}.hkcat>summary::-webkit-details-marker,.hksub>summary::-webkit-details-marker{display:none}.hkcat>summary::before,.hksub>summary::before{content:"▸";color:var(--accent);width:14px}.hkcat[open]>summary::before,.hksub[open]>summary::before{content:"▾"}.hkcat>summary b{font-size:18px}.hksub>summary b{font-size:16px;overflow-wrap:anywhere;min-width:0}.hksub{border-top:1px solid var(--border);padding:4px 0}.hksub .hkrow,.hksub>.hint{margin-left:24px}.hkcount{margin-left:auto;min-width:26px;padding:2px 8px;border-radius:13px;border:1px solid var(--cyan);color:var(--cyan);font-size:13px;font-weight:700;text-align:center}@media(max-width:640px){.hkrow{flex-wrap:wrap}.hkname{flex-basis:100%}.btn.hkkey{flex:1;min-width:0}}.setpanel .btn.primary,.setpanel .btnrow .btn{width:auto}
.swrow .btnrow{flex-wrap:nowrap}

/* v0.27 : effets du micro rangés (onglets, tuiles, pastilles, curseurs groupés) et interrupteurs « M’entendre avec… » */
.chan .vtiles{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:6px}
.chan .vtiles .btn{display:flex;flex-direction:column;align-items:center;justify-content:center;gap:5px;min-height:64px;padding:8px 6px;border-radius:12px;background:var(--surface2);border:1px solid var(--border);color:var(--text);font-size:13px;line-height:16px;font-weight:500;text-align:center}
.chan .vtiles .btn svg{opacity:.85}
.chan .vtiles .btn:hover{border-color:var(--input)}
.chan .vtiles .btn[aria-pressed=true],.chan .vtiles .btn.on{background:rgba(33,230,209,.12);color:var(--cyan);border:1.5px solid var(--cyan);box-shadow:0 0 10px rgba(33,230,209,.3);font-weight:600}
.chan .vtiles .btn.on::before{display:none}
.fxtabs{display:flex;gap:4px;padding:3px;margin:8px 0 2px;border-radius:12px;background:var(--bg);border:1px solid var(--border)}
.fxtabs button{flex:1 1 auto;min-height:36px;padding:0 8px;border:0;border-radius:9px;background:transparent;color:var(--muted);font-size:13px;font-weight:600;cursor:pointer;white-space:nowrap}
.fxtabs button[aria-selected=true]{background:var(--surface2);color:var(--text);box-shadow:inset 0 0 0 1px var(--violet)}
.fxtabs button:focus-visible{outline:2px solid var(--cyan);outline-offset:1px}
.fxpanel{padding-top:2px}
.chan .fxpanel .fxh{margin:12px 0 0;color:var(--text);font-size:13px;opacity:1}
.chan .fxpanel .fxh small{font-weight:400;color:var(--muted);font-size:12px}
.chan .pgrid{display:grid;grid-template-columns:1fr 1fr;gap:6px;margin-top:8px}
.chan .pills{display:flex;flex-wrap:wrap;gap:6px;margin-top:8px}
.chan .pgrid .btn,.chan .pills .btn{min-height:34px;padding:0 12px;border-radius:17px;background:transparent;border:1px solid var(--input);color:var(--text);font-size:13px;font-weight:400;text-align:center}
.chan .pgrid .btn[aria-pressed=true],.chan .pgrid .btn.on,.chan .pills .btn[aria-pressed=true],.chan .pills .btn.on{background:rgba(181,140,255,.16);border:1.5px solid var(--violet);color:var(--text);font-weight:600;box-shadow:none}
.chan .pgrid .btn.on::before,.chan .pills .btn.on::before{display:none}
.mswitch{display:flex;align-items:flex-start;gap:10px;width:100%;margin-top:12px;padding:10px 12px;border-radius:12px;background:transparent;border:1px solid var(--border);color:var(--text);text-align:left;cursor:pointer}
.mswitch:focus-visible{outline:2px solid var(--cyan);outline-offset:2px}
.mswitch .mtrack{flex:none;width:36px;height:20px;margin-top:1px;border-radius:10px;background:var(--surface2);border:1px solid var(--input);position:relative}
.mswitch .mtrack i{position:absolute;top:2px;left:2px;width:14px;height:14px;border-radius:50%;background:var(--muted);transition:left .15s,background .15s}
.mswitch.on{border-color:var(--cyan);background:rgba(33,230,209,.08)}
.mswitch.on .mtrack{background:rgba(33,230,209,.25);border-color:var(--cyan)}
.mswitch.on .mtrack i{left:18px;background:var(--cyan)}
.mswitch b{display:block;font-size:13px;line-height:18px;font-weight:600}
.mswitch small{display:block;margin-top:2px;font-size:12px;line-height:16px;color:var(--muted);font-weight:400}
.calm .mswitch .mtrack i{transition:none}
.chan .calbtn{width:100%;margin-top:12px;min-height:40px;border-radius:12px;background:transparent;border:1px dashed var(--violet);color:var(--text)}
.fxgrp{padding-top:2px}
.fgroup{margin:14px 0 0;font-size:12px;line-height:16px;font-weight:700;letter-spacing:.05em;text-transform:uppercase;color:var(--violet)}
.fgroup:first-child{margin-top:8px}
.frow{margin-top:8px}
.frhead{display:flex;justify-content:space-between;align-items:baseline;gap:10px}
.frhead label{font-size:13px;line-height:18px;color:var(--text)}
.frhead .val{flex:none;font:600 12px/16px ui-monospace,Consolas,monospace;color:var(--cyan)}
.frow input[type=range]{display:block;width:100%;margin-top:2px}
.fxmon{margin:4px 0 12px}
.fxmon .mswitch{margin-top:8px}
.vmonitor{display:none;grid-column:1/-1;max-width:640px}
.vchain[data-tab="voice"] .vmonitor[data-in="voice"],.vchain[data-tab="amb"] .vmonitor[data-in="amb"]{display:block}

/* v0.29 : tuile « + » du Mixeur et sélecteur de source */
.addtile{flex:0 0 264px;width:264px;min-height:320px;align-self:stretch;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:8px;padding:16px;border-radius:18px;border:2px dashed var(--violet);background:rgba(181,140,255,.06);color:var(--text);cursor:pointer;font:inherit;text-align:center}
.addtile svg{color:var(--accent);stroke-width:2}
.offtag{display:none;flex:0 0 100%;text-align:center;margin:2px 0 0;font-size:11px;font-weight:600;padding:1px 8px;border-radius:999px;border:1px solid var(--border);color:var(--muted);white-space:nowrap;vertical-align:middle}
.off .offtag{display:block}
/* v0.59 : l'appli est muette alors qu'un autre processus du même programme joue (Discord a souvent deux processus) : on le dit et on propose de basculer */
.othernote{display:flex;align-items:center;gap:8px;flex-wrap:wrap;margin:8px 0 0;padding:8px 10px;border-radius:12px;border:1px solid var(--warn);background:rgba(255,194,71,.1);color:var(--text);font-size:13px;line-height:18px}
.othernote[hidden],.off .othernote{display:none}
.othernote .otxt{flex:1 1 160px;min-width:0;overflow-wrap:anywhere}
.othernote .btn{flex:none;min-height:36px;padding:4px 14px}
.off .who{flex-wrap:wrap}
.off .teqbox,.off .eqbtn{display:none}   /* piste dont le programme est fermé : juste la piste, comme le Soundboard ; l'égaliseur revient avec le programme */
.off .vm2,.unplug .vm2{opacity:.45}
.chan.unplug,.strip.unplug{border-color:var(--warn);border-style:dashed}
/* périphérique débranché : bandeau en haut de toutes les pages, il disparaît quand le moteur l'a repris */
.lostbar{margin:16px 24px 0;padding:10px 14px;border:1px solid var(--warn);border-radius:12px;background:rgba(255,194,71,.1);color:var(--text);font-size:14px;line-height:20px;overflow-wrap:anywhere}
.lostbar[hidden]{display:none}.lostbar p{margin:0}.lostbar p+p{margin-top:6px}.lostbar b{color:var(--warn)}
#toast.ok{border-color:var(--ok)}
.chan.off .routerow,.chan.off .teqbox,.chan.off .fxmore,.strip.off .routerow,.strip.off .eqbtn{display:none}   /* piste d'un programme fermé : juste la piste, sans tous les détails (ils reviennent avec le programme) */
.addtile b{font-size:16px}
.addtile small{font-size:13px;color:var(--muted)}
.addtile:hover{border-color:var(--accent);background:rgba(255,46,154,.08);box-shadow:0 0 18px rgba(255,46,154,.25)}
.addtile:focus-visible{outline:2px solid var(--cyan);outline-offset:3px}
.pickwrap{position:fixed;inset:0;z-index:90;display:flex;align-items:center;justify-content:center;padding:16px;background:rgba(13,10,24,.82)}
.pickpanel{width:min(560px,100%);max-height:calc(100vh - 32px);display:flex;flex-direction:column;gap:12px;padding:20px;border-radius:18px;background:var(--surface);border:1px solid var(--border);box-shadow:0 12px 40px rgba(0,0,0,.5)}
.pickpanel h2{margin:0;font-size:20px}
.pickpanel .hint{margin:0}
.pickmode{margin:0}
.pickmode .btn{min-height:40px;border-radius:20px;padding:0 16px}
.pickmode .btn[aria-pressed=true]{background:var(--surface2);color:var(--text);border:1.5px solid var(--violet);font-weight:600}
.addlist{display:grid;gap:8px;overflow-y:auto;min-height:120px;max-height:50vh}
.pickfoot{display:flex;justify-content:flex-end}
@media (max-width:640px){.addtile{flex:0 0 auto;width:auto;min-width:240px}}
#sources>.addtile,#sources>.chan{width:auto;min-width:0}
@media (max-width:640px){#sources{grid-template-columns:repeat(auto-fill,minmax(220px,1fr));max-width:none}#sources>.chan{width:auto}}

/* v0.31 : panneau VST3 aux couleurs des modules de la page Voix */
#sec-vst.vmodsec{padding:18px 22px;border-color:var(--violet);box-shadow:0 0 0 1px rgba(181,140,255,.15),0 0 22px rgba(181,140,255,.12)}
.vsthd{display:flex;gap:16px;align-items:center;margin-bottom:14px}
.vsthd .vico{border-color:var(--violet);color:var(--violet);box-shadow:0 0 14px rgba(181,140,255,.3)}
.vsthd .hint{margin:2px 0 0}
#sec-vst .vstslot{position:relative;display:flex;flex-wrap:wrap;gap:10px 14px;align-items:center;background:rgba(33,26,56,.7);border:1px solid var(--border);border-radius:14px;padding:12px 14px;margin-bottom:10px}
#sec-vst .vstslot.st-ok:not(.off){border-color:var(--cyan);box-shadow:0 0 12px rgba(33,230,209,.18)}
#sec-vst .vstslot.st-empty{background:transparent;border:1.5px dashed var(--input)}
#sec-vst .vstslot.st-error{border-color:var(--danger)}
#sec-vst .vsthead{flex:1 1 100%;display:flex;gap:12px;align-items:center}
#sec-vst .vstnum{flex:0 0 auto;width:36px;height:36px;border-radius:50%;display:inline-flex;align-items:center;justify-content:center;border:2px solid var(--violet);color:var(--violet);font-weight:700;font-size:16px}
#sec-vst .vstslot.st-ok:not(.off) .vstnum{border-color:var(--cyan);color:var(--cyan)}
#sec-vst .vstt{flex:1 1 auto;min-width:0}
#sec-vst .vstslot h3{font-size:16px;line-height:22px}
#sec-vst .vstslot .sub{margin:0}
#sec-vst .vstslot .bar{flex:1 1 100%;gap:8px}
#sec-vst .vstslot .bar .btn{min-height:40px;font-size:13px;padding:2px 14px;border-radius:10px}
#sec-vst .vstslot .bar .btn.chip{border-radius:999px;border:1.5px solid var(--input);background:transparent;color:var(--muted)}
#sec-vst .vstslot .bar .btn.chip[aria-pressed=true]{border-color:var(--cyan);color:var(--cyan);background:rgba(33,230,209,.1)}
#sec-vst .vstslot .bar select{min-height:40px;border-radius:10px;font-size:14px;flex:1 1 220px}
#sec-vst .vsthead .btn.marche{flex:0 0 auto;min-height:40px;font-size:13px}
#sec-vst .vstslot.off .vstt h3,#sec-vst .vstslot.off .vstt .sub{opacity:.7}
#sec-vst .vstparams{flex:1 1 100%;display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:8px 24px;margin-top:4px;padding-top:12px;border-top:1px solid var(--border)}
#sec-vst .vstparam{grid-template-columns:minmax(70px,110px) minmax(0,1fr) minmax(52px,84px)}
#sec-vst .vstparam span{font-family:ui-monospace,monospace;font-size:12px;color:var(--text)}
#sec-vst .vstslot .warn,#sec-vst .vstslot .err{flex:1 1 100%;margin:0}
@media (max-width:760px){#sec-vst .vstparams{grid-template-columns:minmax(0,1fr)}.vsthd .vico{width:48px;height:48px}}

.routerow{display:flex;flex-wrap:wrap;gap:8px;margin-top:10px}.routerow[hidden]{display:none}
.vodhelp{margin-top:18px;border-top:1px solid var(--border);padding-top:14px}.vodhelp h3{margin:0 0 6px}.vodsteps{padding-left:20px}.vodsteps li{margin-bottom:6px}
.whybtn{width:100%;min-height:40px;margin-top:8px;border-radius:10px;border:1.5px solid var(--violet);background:transparent;color:var(--violet);font-weight:600;font-size:13px;line-height:16px}
.whyrow{margin:0 0 16px;max-width:360px}
.profsel{min-height:40px;font-size:14px}
.duckcard>summary{display:flex;align-items:center;gap:8px}.duckstate{font-weight:400}.ducklive{margin-left:auto;color:var(--cyan);font-size:12px}
.duckcard .hint{margin:8px 0 6px}
.ducklist{display:flex;flex-wrap:wrap;gap:6px;margin-bottom:8px}.ducklist .duckchip{min-height:32px;padding:0 10px;font-size:12px;max-width:100%;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}.ducklist .duckchip.on{border-color:var(--cyan);color:var(--cyan)}
.profrow{display:flex;flex-wrap:wrap;align-items:center;justify-content:space-between;gap:10px;padding:12px 0;border-top:1px solid var(--border)}.profname{min-width:0;flex:1 1 140px}.profname b{display:block;font-size:16px;overflow-wrap:anywhere}.profname small{color:var(--cyan);font-size:12px}
.profrow .btnrow{margin:0;flex-wrap:wrap}.profrow .btn{min-height:40px}.profrow .btn.primary{min-height:40px;padding:0 16px}
.profnew{display:flex;flex-wrap:wrap;gap:10px;padding-top:14px;border-top:1px solid var(--border)}.profnew input{flex:1 1 220px;width:auto}
.sr-file{position:absolute;width:1px;height:1px;opacity:0;pointer-events:none}
.diagsay{font-size:18px;font-weight:600;margin:0 0 12px}.diagmeter{height:12px}.diagcount{color:var(--text)}
.diagitem{border:1px solid var(--border);border-left-width:4px;border-radius:10px;padding:12px 14px;margin-bottom:10px;background:var(--surface2)}.diagitem.bad{border-left-color:var(--danger)}.diagitem.warn{border-left-color:var(--warn)}.diagitem.ok{border-left-color:var(--ok)}
.diagitem b{display:block;font-size:15px}.diagitem .txt{display:block;color:var(--muted);font-size:13px;line-height:18px;margin-top:4px}.diagitem .diagfix{margin-top:10px;min-height:36px;border-radius:8px}
.routerow .lab{flex:0 0 100%;font-size:12px;color:var(--muted)}
.routerow .routebtn{flex:1 1 0;min-width:0;justify-content:center;min-height:40px;padding:0 10px;font-weight:600;font-size:14px}.routerow .routebtn[hidden]{display:none}.routerow.three{gap:4px}.routerow.three .routebtn{padding:0 2px;font-size:12px}.routerow.three .routebtn.on::before{margin-right:2px;font-size:12px}
.routerow .routebtn.on::before{display:inline-block;content:"✓";width:auto;height:auto;border-radius:0;background:none;box-shadow:none;margin:0 6px 0 0;vertical-align:baseline;font-size:14px;line-height:1}
.volcard{margin-top:10px}.volh{margin:0 0 6px;font-size:13px;line-height:18px;font-weight:600;color:var(--muted)}
.volrow{display:flex;align-items:center;gap:8px}.volrow .vlab{flex:0 0 52px;font-size:13px;color:var(--text)}.volrow input[type=range]{flex:1;min-width:0}.volrow .val{flex:0 0 58px;text-align:right;font-size:12px;color:var(--muted)}
.hbrow{display:flex;align-items:center;gap:8px}.hbrow .vlab{flex:0 0 52px;font-size:13px;color:var(--text)}.hbrow input[type=range]{flex:1;min-width:0}.hbrow .val{flex:0 0 58px;text-align:right;font-size:12px;color:var(--muted)}.hbcard>summary{cursor:pointer;margin:0;list-style:none}.hbcard>summary::-webkit-details-marker{display:none}.hbcard>summary::after{content:'›';float:right;font-size:16px;transition:transform .15s}.hbcard[open]>summary{margin-bottom:8px}.hbcard[open]>summary::after{transform:rotate(90deg)}.hbcard>summary:focus-visible{outline:2px solid var(--focus,var(--accent));outline-offset:3px;border-radius:4px}.hbtog{width:100%;margin:8px 0 4px;text-align:left}.btn.hbtog.on{background:rgba(33,230,209,.12);border-color:var(--cyan);color:var(--cyan);font-weight:600}.hbtog:first-of-type{margin-top:0}

.wizpanel{width:min(600px,100%);overflow:auto}
.wizstep{margin:0;font-size:13px;color:var(--muted)}
.wiztxt{margin:0;font-size:15px;line-height:22px;color:var(--text)}
.wizcards{display:grid;grid-template-columns:repeat(3,1fr);gap:10px}
.wizcard{display:flex;flex-direction:column;align-items:center;text-align:center;gap:6px;padding:14px 8px;border-radius:14px;border:1px solid var(--border);background:var(--surface2);color:var(--cyan)}
.wizcard b{color:var(--text);font-size:15px}.wizcard small{color:var(--muted);font-size:13px;line-height:17px}
.wizmeter{display:flex;flex-direction:column;gap:6px}.wizmeter .hm{flex:none;height:14px}.wizsub{font-size:13px;color:var(--muted)}
.wizwarn{margin:0;padding:10px 12px;border-radius:12px;border:1px solid var(--warn);background:rgba(255,194,71,.1);color:var(--text);font-size:14px;line-height:20px}
.wizok{margin:0;padding:10px 12px;border-radius:12px;border:1px solid var(--ok);background:rgba(61,220,151,.1);color:var(--text);font-size:14px;line-height:20px}
.cablehelp{display:flex;flex-direction:column;gap:6px;padding:12px;border-radius:12px;border:1px solid var(--violet);background:rgba(123,47,247,.12);color:var(--text);font-size:14px;line-height:20px}.cablehelp p{margin:0}.cablehelp b{font-size:15px}a.btn{display:inline-flex;align-items:center;text-decoration:none;color:inherit}
.wizerr{margin:0;color:var(--danger);font-size:14px}.wizerr:empty{display:none}
.wizsum{display:grid;gap:8px}
.wizfoot{display:flex;flex-wrap:wrap;gap:10px;justify-content:flex-end;margin-top:4px}.wizfoot .btn{min-height:44px}
.wizfoot #wiz-skip,.wizfoot #tour-quit{margin-right:auto}
.tourwrap{position:fixed;inset:0;z-index:100}.tourwrap.dim{background:rgba(13,10,24,.82)}
.tourhole{position:fixed;display:none;border-radius:14px;border:2px solid var(--accent);box-shadow:0 0 0 100vmax rgba(13,10,24,.82),0 0 18px rgba(255,46,154,.6);pointer-events:none}
.tourpop{position:fixed;width:min(390px,calc(100vw - 16px));display:flex;flex-direction:column;gap:10px;padding:16px;border-radius:16px;background:var(--surface);border:1px solid var(--violet);box-shadow:0 12px 40px rgba(0,0,0,.55)}
.tourpop h2{margin:0;font-size:18px;line-height:24px}
.tourpop .wizfoot{flex-wrap:nowrap}.tourpop .wizfoot .btn{padding:0 12px;white-space:nowrap}
.tourpop.sheet{left:8px;right:8px;bottom:8px;top:auto;width:auto}
@media (max-width:640px){.wizcards{grid-template-columns:1fr}.wizcard{flex-direction:row;text-align:left;justify-content:flex-start;padding:10px 14px}}

/* soundboard 0.38 : pads colorés, barre de progression, volume, ajout de sons */
.padhead{display:flex;flex-wrap:wrap;align-items:center;gap:12px;margin-bottom:14px}.padhead .hint{flex:1 1 260px;margin:0}
#sec-pads.drop{outline:2px dashed var(--cyan);outline-offset:4px;border-radius:16px}
.padstatus{margin:0 0 12px;padding:10px 14px;border-radius:10px;border:1px solid var(--border);background:var(--surface2);color:var(--text);font-size:14px;line-height:20px}.padstatus.bad{border-color:var(--danger)}
.pad.c0{--pc:var(--accent)}.pad.c1{--pc:var(--cyan)}.pad.c2{--pc:#8B7BFF}.pad.c3{--pc:var(--ok)}.pad.c4{--pc:var(--warn)}.pad.c5{--pc:#FF8A5C}
.pad .go .ini{color:#12060D}.pad.c2 .go .ini{color:#12060D;background:var(--pc)}
.pad .pbar{display:block;height:6px;border-radius:3px;background:rgba(255,255,255,.1);overflow:hidden}.pad .pbar i{display:block;height:100%;width:0;background:var(--pc);border-radius:3px}
.pad .dest{display:flex;gap:6px;flex-wrap:nowrap}.pad .dest .btn.sw{flex:1 1 0;min-height:56px;min-width:0;grid-template-columns:auto 1fr;gap:6px 5px;padding:8px 7px;font-size:12px}
.pad .btn.sw[aria-pressed=true]{border-color:var(--pc);color:var(--text);box-shadow:inset 0 0 10px color-mix(in srgb,var(--pc) 25%,transparent)}
.pad .padvol{display:flex;align-items:center;gap:10px}.pad .padvol input[type=range]{flex:1 1 90px;min-width:70px}.pad .padvol .vl{color:var(--muted);font-size:13px}.pad .padvol .vt{min-width:52px;text-align:right;font-size:13px;color:var(--text);font-variant-numeric:tabular-nums}
.btn.loopbtn{min-height:32px;padding:0 12px;font-size:13px;border-radius:8px}.btn.loopbtn[aria-pressed=true]{border-color:var(--cyan);color:var(--cyan)}
.pad .padfoot{display:flex;align-items:center;justify-content:space-between;gap:8px;min-height:36px}.pad .pfsub{display:flex;flex-wrap:wrap;align-items:center;gap:8px;min-width:0}.pad .padfoot:not(.editing) .pfsub{flex-wrap:nowrap}.pad .padfoot.editing{display:block}.pad .padfoot.editing .loopbtn{display:none}.pad .padfoot .ask{flex:1 1 100%;font-size:13px;line-height:18px;color:var(--text)}
.btn.sm{min-height:32px;padding:0 12px;font-size:13px;border-radius:8px}.btn.sm.danger{border-color:var(--danger);color:var(--danger)}
.pad .renin{flex:1 1 120px;min-width:0;min-height:32px;padding:0 10px;border-radius:8px;border:1px solid var(--input);background:var(--surface);color:var(--text);font:inherit;font-size:14px}
.padempty{padding:28px;text-align:center;font-size:15px}
/* ---- finition épurée (0.44) : pas de halos, bordures fines, une couleur d'accent par zone, plus d'air ---- */
.rb[aria-current=page],.top .views .btn[aria-pressed=true],.btn.primary,.btn.pinkout:hover,.sico,.sico.violet,.sico.cyan,.vico,.t-cyan .vico,.t-violet .vico,.t-blue .vico,.btn.marche.on,.matrix .btn.on,.fxchip.on,.fxnode.pink .fxchip.on,.fxnode.violet .fxchip.on,.btn.settab[aria-selected=true],.chan .fx .btn.on,.chan .vtiles .btn[aria-pressed=true],.chan .vtiles .btn.on,.appico.dev[data-glyph=mic],.vsthd .vico,#sec-vst .vstslot.st-ok:not(.off),.addtile:hover,.addrow .btn:hover,.mutebtn.cutall,.btn.stopall,.pad.playing .go,#sec-vst.vmodsec,.vmod:not(:last-child)::after,.vmodsec:not(:last-child)::after,.fxnode:not(:last-child)::after,.vf2 .tick.z,.vf2 input::-webkit-slider-runnable-track,#auto-toggle[aria-pressed=true]::before,.btn.tgl[aria-checked=true] .knob,.rb[aria-current=page]::before{box-shadow:none}
input[type=range]::-webkit-slider-thumb{box-shadow:0 1px 4px rgba(0,0,0,.55)}
.chan .vf input::-webkit-slider-thumb,.vf2 input::-webkit-slider-thumb{box-shadow:0 2px 6px rgba(0,0,0,.5)}
.card{border-color:rgba(255,255,255,.07)}
.chan{border:1px solid rgba(255,255,255,.07);background:var(--surface)}
.vmod,.vmodsec{border-color:rgba(255,255,255,.07)}
.sico,.vico,.appico.dev{border-width:1.5px}
.vico,.sico{background:rgba(255,255,255,.03)}
.rb[aria-current=page]{background:rgba(255,46,154,.12)}
.rb[aria-current=page]::before{width:3px}
.top .views .btn[aria-pressed=true]{background:rgba(255,46,154,.22);color:var(--text)}
.btn.primary{box-shadow:none}
.btn.pinkout{border:1px solid var(--input);color:var(--text);font-weight:600}
.btn.pinkout:hover{border-color:var(--accent);color:var(--accent);background:rgba(255,46,154,.08)}
.hint{color:var(--muted);max-width:74ch}
.ptitle{font-size:30px;line-height:38px;font-weight:600}
.health .hl{font-size:12px;line-height:17px;color:var(--muted);opacity:.85}
.mutebtn{font-weight:500}
.dockbody .volcard>h3,.dockbody .volcard>summary{font-size:13px;font-weight:600;color:var(--muted)}
.kv{white-space:nowrap}
.brand{display:flex;flex-direction:column;justify-content:center;gap:0;flex:0 0 auto}
.brand .logo{margin-right:0}
.tagline{margin:-3px 0 0 48px;font-size:12px;line-height:14px;color:var(--muted);letter-spacing:.01em;white-space:nowrap}
@media (max-width:640px){.tagline{margin-left:44px}}
/* ---- écran d'ouverture : logo, slogan et petite table de mixage qui s'anime (0.48) ---- */
#splash{position:fixed;inset:0;z-index:9999;background:var(--bg);display:flex;align-items:center;justify-content:center;opacity:1;transition:opacity .4s ease}
#splash.out{opacity:0;pointer-events:none}
.spin{display:flex;flex-direction:column;align-items:center;gap:14px}
.spin svg{opacity:0;transform:translateY(8px) scale(.94);animation:splogo .6s ease-out .1s forwards}
.spword{font-size:44px;line-height:48px;font-weight:700;letter-spacing:-.01em;color:var(--text);opacity:0;animation:spfade .5s ease-out .35s forwards}
.spmix{display:flex;gap:18px;align-items:flex-end;height:110px;margin-top:10px;opacity:0;animation:spfade .4s ease-out .5s forwards}
.spch{position:relative;width:18px;height:110px;display:block}
.spgr{position:absolute;left:7px;top:0;bottom:0;width:4px;border-radius:2px;background:var(--border)}
.spm{position:absolute;left:-5px;bottom:0;width:4px;height:100%;border-radius:2px;background:var(--cyan);transform-origin:bottom;transform:scaleY(.1);animation:spmeter 2s ease-in-out .6s forwards}
.spcap{position:absolute;left:0;width:18px;height:10px;border-radius:3px;background:var(--text);bottom:5%;animation:spcap 2s ease-in-out .6s forwards}
.spch:nth-child(odd) .spm{background:var(--accent)}
.spch:nth-child(3n) .spm{background:var(--violet)}
.spch:nth-child(1){--a:0.2;--b:0.72;--c:0.35;--d:0.58}
.spch:nth-child(2){--a:0.6;--b:0.25;--c:0.78;--d:0.44}
.spch:nth-child(3){--a:0.35;--b:0.85;--c:0.48;--d:0.7}
.spch:nth-child(4){--a:0.8;--b:0.4;--c:0.2;--d:0.52}
.spch:nth-child(5){--a:0.45;--b:0.68;--c:0.88;--d:0.4}
.spch:nth-child(6){--a:0.25;--b:0.55;--c:0.32;--d:0.62}
.spslog{margin:6px 0 0;font-size:16px;line-height:22px;color:var(--muted);opacity:0;animation:spfade .6s ease-out 1.3s forwards}
@keyframes splogo{to{opacity:1;transform:none}}
@keyframes spfade{to{opacity:1}}
@keyframes spcap{0%{bottom:5%}30%{bottom:calc(var(--a) * 88%)}55%{bottom:calc(var(--b) * 88%)}78%{bottom:calc(var(--c) * 88%)}100%{bottom:calc(var(--d) * 88%)}}
@keyframes spmeter{0%{transform:scaleY(.1)}30%{transform:scaleY(calc(var(--a) * .9 + .05))}55%{transform:scaleY(calc(var(--b) * .9 + .05))}78%{transform:scaleY(calc(var(--c) * .9 + .05))}100%{transform:scaleY(calc(var(--d) * .9 + .05))}}
@media (prefers-reduced-motion:reduce){.spin svg,.spword,.spmix,.spslog{animation:none;opacity:1;transform:none}.spcap,.spm{animation:none}.spcap{bottom:calc(var(--d) * 88%)}.spm{transform:scaleY(calc(var(--d) * .9 + .05))}}
.langsw{display:inline-flex;align-items:center;gap:8px;min-height:36px;padding:0 4px;background:none;border:0;color:var(--muted);font:inherit;font-weight:600;cursor:pointer;flex:none}
.langsw i{position:relative;width:34px;height:20px;border-radius:10px;background:var(--surface2);border:1px solid var(--input);box-sizing:border-box}
.langsw i::after{content:"";position:absolute;top:2px;left:2px;width:14px;height:14px;border-radius:50%;background:var(--text);transition:transform .15s}
.langsw[aria-pressed=true]{color:var(--text)}.langsw[aria-pressed=true] i{background:var(--accent);border-color:var(--accent)}.langsw[aria-pressed=true] i::after{transform:translateX(14px)}
.langsw:focus-visible{outline:2px solid var(--cyan);outline-offset:2px;border-radius:6px}
@media (max-width:800px){header.top{gap:10px}.top .views .btn{padding:4px 11px;font-size:14px}}
@media (max-width:800px) and (min-width:641px){.langsw span{font-size:0}.langsw span::after{content:"EN";font-size:14px}}

/* v0.66 : fenêtre « Quoi de neuf » et nouvelle version, au premier plan sur fond flou */
.newswrap{position:fixed;inset:0;z-index:95;display:flex;align-items:center;justify-content:center;padding:16px;background:rgba(13,10,24,.55);-webkit-backdrop-filter:blur(14px);backdrop-filter:blur(14px);animation:newsin .25s ease}
.newspanel{width:min(580px,100%);max-height:calc(100vh - 32px);display:flex;flex-direction:column;border-radius:22px;background:var(--surface);border:1px solid var(--border);box-shadow:0 24px 70px rgba(0,0,0,.6),0 0 0 1px rgba(255,46,154,.12),0 0 40px rgba(181,140,255,.16);overflow:hidden;animation:newsup .3s ease}
.newshead{padding:22px 24px 16px;border-bottom:1px solid var(--border);background:linear-gradient(135deg,rgba(255,46,154,.16),rgba(181,140,255,.08) 55%,rgba(33,230,209,.1))}
.newshead .kicker{margin:0 0 6px;font-size:12px;line-height:16px;font-weight:700;letter-spacing:.08em;text-transform:uppercase;color:var(--cyan)}
.newshead h2{margin:0;font-size:24px;line-height:30px}
.newshead p{margin:6px 0 0;font-size:14px;line-height:20px;color:var(--muted)}
.newslist{overflow-y:auto;padding:6px 24px;min-height:0}
.newsver{margin:16px 0 0;font-size:13px;line-height:18px;font-weight:700;color:var(--muted)}
.newsitem{display:flex;gap:14px;align-items:flex-start;padding:14px 0;border-bottom:1px solid var(--border)}
.newsitem:last-child{border-bottom:0}
.newstag{flex:0 0 96px;text-align:center;padding:3px 0;border-radius:999px;border:1px solid var(--cyan);color:var(--cyan);font-size:12px;line-height:16px;font-weight:700}
.newstag.fix{border-color:var(--accent);color:var(--accent)}.newstag.better{border-color:var(--violet);color:var(--violet)}
.newsitem b{display:block;font-size:16px;line-height:22px}
.newsitem span.txt{display:block;margin-top:2px;font-size:14px;line-height:20px;color:var(--muted)}
.newsfoot{display:flex;flex-wrap:wrap;gap:10px;justify-content:flex-end;align-items:center;padding:14px 24px 18px;border-top:1px solid var(--border)}
.newsfoot .btn{min-height:44px;border-radius:12px;padding:0 22px;font-weight:600}
.newsfoot a.btn{display:inline-flex;align-items:center;justify-content:center;text-decoration:none;color:var(--text)}
.newsfoot a.btn.news-main{color:var(--on-accent)}
.newsfoot .upmsg{flex:1 0 100%;margin:0;font-size:14px;line-height:20px;color:var(--muted)}
.newsfoot .upmsg:focus{outline:none}
.donemark{display:flex;align-items:center;justify-content:center;width:52px;height:52px;margin:0 0 12px;border-radius:50%;background:var(--cyan);color:var(--on-cyan);font-size:30px;font-weight:700;box-shadow:0 0 24px rgba(33,230,209,.45)}
.upscreen{position:fixed;inset:0;z-index:98;display:flex;overflow:auto;padding:16px;background:var(--bg)}
.upbox{margin:auto;width:min(420px,100%);display:flex;flex-direction:column;align-items:center;gap:16px;text-align:center}
.upbox:focus{outline:none}
.upbox h2{margin:0;font-size:26px;line-height:32px}
.upbox .upmsg{margin:0;font-size:15px;line-height:22px;color:var(--text);min-height:22px}
.uphint{margin:0;font-size:14px;line-height:20px;color:var(--muted)}
.upwait{display:flex;gap:8px;align-items:center;height:56px}
.upwait i{width:8px;height:56px;border-radius:999px;background:var(--cyan);transform:scaleY(.3);animation:upwave 1s ease-in-out infinite}
.upwait i:nth-child(2){animation-delay:.12s;background:var(--violet)}.upwait i:nth-child(3){animation-delay:.24s;background:var(--accent)}.upwait i:nth-child(4){animation-delay:.36s;background:var(--violet)}.upwait i:nth-child(5){animation-delay:.48s}
@keyframes upwave{50%{transform:scaleY(1)}}
.upsteps{list-style:none;margin:0;padding:0;width:100%;text-align:left;border:1px solid var(--border);border-radius:16px;background:var(--surface)}
.upsteps li{display:flex;align-items:center;gap:12px;padding:12px 16px;color:var(--muted)}
.upsteps li+li{border-top:1px solid var(--border)}
.upsteps li i{flex:0 0 18px;height:18px;border-radius:50%;border:2px solid var(--border)}
.upsteps li.now{color:var(--text);font-weight:600}
.upsteps li.now i{border-color:var(--cyan);border-right-color:transparent;animation:upspin .8s linear infinite}
.upsteps li.done{color:var(--text)}
.upsteps li.done i{border-color:var(--cyan);background:var(--cyan)}
.upst{margin-left:auto;font-size:12px;font-weight:400;color:var(--muted)}
@keyframes upspin{to{transform:rotate(360deg)}}
.upbar:indeterminate{background:linear-gradient(90deg,var(--border) 0 35%,var(--cyan) 50%,var(--border) 65% 100%);background-size:200% 100%;animation:upslide 1.2s linear infinite}
.upbar:indeterminate::-webkit-progress-bar{background:transparent}
@keyframes upslide{from{background-position:100% 0}to{background-position:-100% 0}}
.upbar{flex:0 0 auto;width:100%;height:8px;border:0;border-radius:999px;overflow:hidden;background:var(--border);-webkit-appearance:none;appearance:none}
.upbar::-webkit-progress-bar{background:var(--border)}
.upbar::-webkit-progress-value{background:var(--cyan)}
.upbar::-moz-progress-bar{background:var(--cyan)}
.newsfoot .btn.news-main{background:var(--accent);border-color:var(--accent);color:var(--on-accent);box-shadow:0 0 18px rgba(255,46,154,.45)}
.btn.updbtn{margin-left:auto;border-color:var(--cyan);color:var(--cyan);border-radius:999px;font-weight:600;white-space:nowrap}
.btn.updbtn[hidden]{display:none}
.btn.updbtn~.views{margin-left:0}
@keyframes newsin{from{opacity:0}to{opacity:1}}
@keyframes newsup{from{transform:translateY(14px)}to{transform:none}}
@media (max-width:640px){.newsitem{flex-direction:column;gap:6px}.newstag{flex:none;width:96px}.newsfoot .btn{flex:1 1 100%;justify-content:center}.btn.updbtn{margin-left:0;order:3}}
</style>
</head>
<body>
<div id="splash" aria-hidden="true"><div class="spin"><svg viewBox="4 -10 224 224" width="90" height="90" aria-hidden="true" focusable="false"><g fill="none" stroke-linecap="round" stroke-linejoin="round"><path d="M52.4 181.6L43.9 190.1" stroke="#21E6D1" stroke-width="7"/><path d="M32.9 152.4L21.8 157.0" stroke="#21E6D1" stroke-width="7"/><path d="M26.0 118.0L14.0 118.0" stroke="#21E6D1" stroke-width="7"/><path d="M32.9 83.6L21.8 79.0" stroke="#21E6D1" stroke-width="7"/><path d="M52.4 54.4L43.9 45.9" stroke="#21E6D1" stroke-width="7"/><path d="M81.6 34.9L77.0 23.8" stroke="#21E6D1" stroke-width="7"/><path d="M116.0 28.0L116.0 16.0" stroke="#21E6D1" stroke-width="7"/><path d="M150.4 34.9L155.0 23.8" stroke="#21E6D1" stroke-width="7"/><path d="M179.6 54.4L188.1 45.9" stroke="#21E6D1" stroke-width="7"/><path d="M199.1 83.6L210.2 79.0" stroke="#4A3B73" stroke-width="7"/><path d="M206.0 118.0L218.0 118.0" stroke="#4A3B73" stroke-width="7"/><circle cx="116" cy="118" r="62" stroke="#F3F0FA" stroke-width="24"/><path d="M116 118L140.0 94.0" stroke="#21E6D1" stroke-width="20"/><path d="M140 138L190 172" stroke="#FF2E9A" stroke-width="24"/></g></svg><div class="spword">Soriq</div><div class="spmix"><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span><span class="spch"><span class="spm"></span><span class="spgr"></span><span class="spcap"></span></span></div><p class="spslog">Every voice in its place.</p></div></div>
<header class="top">
  <div class="brand"><div class="logo"><svg viewBox="28 20 188 188" width="36" height="36" aria-hidden="true" focusable="false"><g fill="none" stroke-linecap="round" stroke-linejoin="round"><circle cx="116" cy="118" r="62" stroke="#F3F0FA" stroke-width="24"/><path d="M116 118L146 80" stroke="#21E6D1" stroke-width="20"/><path d="M140 138L190 172" stroke="#FF2E9A" stroke-width="24"/></g><circle cx="150" cy="76" r="14" fill="#21E6D1"/></svg><span>Soriq</span></div><p class="tagline">Every voice in its place.</p></div>
  <div class="engine"><button type="button" class="chipbtn" id="engine-btn" aria-haspopup="true" aria-expanded="false" aria-controls="engine-menu" title="Troubleshooting: restart the audio or the engine"><span class="chip" id="conn" role="status">Connecting…</span></button>
  <div class="menu" id="engine-menu" hidden>
  <div class="restart" id="restart-box"><button type="button" class="btn" id="audio-btn" title="Use it when audio crackles or your voice lags: closes and reopens the audio streams (mic, headphones, voice chat, stream) without restarting the app or reloading the page">Restart audio</button><span class="hint nomargin" id="audio-note" role="status" hidden></span><button type="button" class="btn" id="restart-btn" title="Slower: the whole engine stops and starts again, and the page reloads. Use it if “Restart audio” is not enough">Restart engine</button><span id="restart-ask" hidden><span class="hint nomargin">The whole engine restarts and the page reloads. Your settings and tracks are kept.</span><button type="button" class="btn warn" id="restart-yes">Restart now</button><button type="button" class="btn" id="restart-no">Cancel</button></span></div>
  </div></div>
  <span class="spacer"></span>
  <button type="button" class="btn updbtn" id="upd-btn" hidden></button>
  <div class="views" id="viewsw" role="group" aria-label="View choice"><button type="button" class="btn" id="tab-simple" aria-pressed="true">Simple view</button><button type="button" class="btn" id="tab-adv" aria-pressed="false">Advanced view</button></div>
  <button type="button" class="langsw" id="lang-btn" aria-pressed="false" lang="en" title="Back to French"><span>English</span><i aria-hidden="true"></i></button>
</header>
<div class="shell">
<nav class="rail" id="rail" aria-label="Pages"></nav>
<div class="stage">
<div class="lostbar" id="lostbar" role="alert" hidden></div>
<main id="view-simple" data-page="mixeur"><h2 class="ptitle">Mixer</h2>
  <section class="flat" aria-label="Mixer sources"><p class="hint">Headphones: what you hear. Voice chat: what goes to Discord and your stream. “Sends to” picks where. The two sliders are independent.</p><div id="sources"></div></section>
</main>
<main id="view-adv" class="adv" data-page="mixeur" hidden><h2 class="ptitle">Mixer · Advanced view</h2>
  <section aria-labelledby="h-console"><h2 id="h-console">Mixing desk</h2><p class="hint">One strip per source. Drag a slider to adjust, double-click to go back to 0 dB. The top of the scale boosts quiet sources (up to +60 dB).</p><div class="console" id="adv-strips"></div><div class="eqdrawer" id="adv-eq" hidden></div></section>
  <section aria-labelledby="h-rack"><h2 id="h-rack">Effects, in signal order</h2><p class="hint">Your mic effects, in order. Click to turn them on or off; fine tuning is in Voice.</p><div id="adv-rack"></div></section>
  </main>
<main id="page-voix" data-page="voix" hidden><h2 class="ptitle">Voice</h2><div class="vtabs" id="vtabs" role="tablist" aria-label="Voice page sections" hidden></div><div id="voice-chain" class="vchain" data-tab="chain" role="tabpanel" aria-label="Your voice chain"></div><p class="hint" id="voice-empty" hidden>No mic with effects yet.</p><section id="sec-vst" aria-labelledby="h-vst" hidden><div class="vsthd"><span class="vico" aria-hidden="true"><svg viewBox="0 0 24 24" width="30" height="30" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M9 3v5M15 3v5M7 8h10v3a5 5 0 0 1-10 0zM12 16v5"/></svg></span><div><h2 id="h-vst" class="sub">VST3 plugins on the mic</h2><p class="hint">Up to 4 plugins on your mic, <b>before echo and reverb</b>. For voice chat and stream; your headphones stay direct, unless you use “In my headphones too”.</p></div></div>
  <div class="vstnote" id="vst-note" role="alert" hidden><span id="vst-note-t"></span><button type="button" class="btn" id="vst-note-ok">Got it</button></div>
  <div id="vst-slots"></div>
  <details id="vst-folders"><summary>Where to look for plugins</summary><p class="hint">Soriq looks in the usual VST3 folders. Is your plugin somewhere else? Add its folder.</p><div class="vstdirs" id="vst-dirs"></div>
  <div class="tools"><input type="text" id="vst-dir-in" aria-label="Path of the folder to add" placeholder="C:\Path\to\your\plugins"><button type="button" class="btn" id="vst-dir-add">Add this folder</button><button type="button" class="btn" id="vst-rescan">Refresh list</button></div></details></section></main>
<main id="page-soundboard" data-page="soundboard" hidden><h2 class="ptitle">Soundboard</h2><section id="sec-pads" class="panel" aria-label="Soundboard"><div id="pad-head" class="padhead"><button id="pad-add" class="btn pinkout" type="button" hidden>Add sounds</button><input id="pad-file" type="file" accept="audio/*,.wav,.mp3,.ogg,.m4a,.flac" multiple hidden aria-label="Choose audio files"><button id="pad-stop" class="btn stopall" type="button" hidden><span class="sq" aria-hidden="true"></span>Stop all</button><p id="pad-hint" class="hint">Click a pad to play it. Headphones, Voice chat and Stream choose where it goes.</p></div><p id="pad-status" class="padstatus" role="status" hidden></p><div id="pads"></div></section></main>
<main id="page-sources" data-page="sources" hidden><h2 class="ptitle">Sources</h2><section id="sec-add" class="flat" aria-label="Add a source"><p class="hint">Add an app, a game or an audio device. Each source has its own Headphones and Voice chat settings.</p>
  <div class="autobox" id="auto-box" hidden><div class="tools"><button type="button" class="btn" id="auto-toggle" aria-pressed="false">Automatically add apps that play sound</button></div>
  <p class="hint" id="auto-help"></p><p class="hint" id="auto-limit" hidden>Limit reached (16 automatic additions). Restart the engine, or add by hand.</p>
  <div id="auto-ign-box" hidden><p class="hint" id="auto-ign-title">Removed by you: they won’t come back on their own.</p><div class="autoign" id="auto-ign" role="group" aria-label="Ignored apps"></div></div></div>
  <div class="autobox" id="wait-box" hidden><p class="hint" id="wait-title">Waiting: they come back on their own, with their settings, as soon as the app launches.</p><div class="autoign" id="wait-list" role="group" aria-label="Waiting tracks"></div></div>
  <div class="views modes" role="group" aria-label="Type of source to add"><button type="button" class="btn" id="add-app" aria-pressed="true">App or game</button><button type="button" class="btn" id="add-dev" aria-pressed="false">Audio device</button></div>
  <div class="twocol"><div class="panel"><div class="phead"><h2 id="h-add" class="sub">Detected apps and games</h2><button type="button" class="btn" id="add-refresh">Refresh list</button></div><p class="hint" id="add-help"></p><div id="add-list" role="list" aria-label="Available sources"></div></div>
  <div class="panel"><div class="phead"><h2 id="h-active" class="sub">Active sources</h2></div><div id="active-list" role="list" aria-label="Active sources"></div></div></div></section></main>

<main id="page-sante" data-page="sante" hidden><h2 class="ptitle">Health</h2><section class="flat" aria-label="Audio health"><p class="hint">Time taken by each engine cycle. Useful when audio crackles or your voice lags.</p><div class="whyrow"><button type="button" class="btn whybtn" id="why-btn2">Why can’t they hear me?</button></div><div id="health-slot"></div></section></main>
<main id="page-reglages" data-page="reglages" hidden><h2 class="ptitle">Settings</h2><section class="flat" aria-label="Settings"><div id="set-body"></div></section><div id="obs-home" hidden><section id="sec-obs" class="obs" aria-labelledby="h-obs"><h2 id="h-obs" class="sub">In your streaming software</h2><p class="hint" id="obs-intro">What your streaming software receives, source by source.</p><div id="obs-body"></div></section></div></main>
</div>
<aside class="dock" id="dock" aria-labelledby="h-out"><div class="dockhead"><h2 id="h-out">Outputs</h2><button type="button" class="btn dockbtn" id="dock-toggle" aria-expanded="true" aria-controls="outs" aria-label="Collapse the Outputs panel">‹›</button></div><div class="dockbody" id="outs"></div></aside>
</div>
<div id="toast" role="alert"></div>
<script>
(function(){
'use strict';
var TOKEN=document.querySelector('meta[name="soriq-token"]').content;
var $=function(id){return document.getElementById(id)};
/* langue : le moteur sert la page française ou anglaise ; l’interrupteur enregistre le choix puis recharge */
var EN=document.documentElement.lang==='en';
$('lang-btn').setAttribute('aria-pressed',EN?'true':'false');
$('lang-btn').addEventListener('click',function(){send('POST','/v1/settings/lang',{v:EN?'fr':'en'}).then(function(){location.reload()}).catch(function(){})});
function h(tag,attrs,kids){var e=document.createElement(tag);if(attrs)for(var k in attrs){if(k==='text')e.textContent=attrs[k];else if(k==='class')e.className=attrs[k];else e.setAttribute(k,attrs[k]);}(kids||[]).forEach(function(c){if(c)e.appendChild(c)});return e}
function dbTxt(d){return d<=-90?'−∞ dBFS':d.toFixed(1).replace('-','−')+' dBFS'}
function fmt(db){return (db>0?'+':'')+db.toFixed(1).replace('-','−')}
function toDb(v){return v>1e-5?20*Math.log10(v):-99}
function pct(v){var d=toDb(v);return Math.max(0,Math.min(100,(d+60)/60*100))}
function setMeterDb(el,d){el.style.width=Math.max(0,Math.min(100,(d+60)/60*100)).toFixed(1)+'%';el.className=d>-3?'clip':d>-12?'warn':''}
function setMeter(el,v){setMeterDb(el,toDb(v))}
function srcDb(s){return s.level_db!==undefined?s.level_db:toDb(s.peak)}
var toastT=0;function toast(m,good){var t=$('toast');t.textContent=m;t.classList.toggle('ok',!!good);t.style.display='block';clearTimeout(toastT);toastT=setTimeout(function(){t.style.display='none'},3500)}

/* ---- API ---- */
var connOk=null;
function setConn(ok,msg){if(connOk===ok&&!msg)return;connOk=ok;var c=$('conn');c.textContent=msg||(ok?'Engine connected':'Engine unreachable');c.className='chip '+(ok?'ok':'bad')}
var restarting=false;
function api(method,path,query,body){
  if(restarting&&path!=='/v1/engine/restart')return Promise.reject(new Error('restart'));
  var q='';if(query){q='?'+Object.keys(query).map(function(k){return encodeURIComponent(k)+'='+encodeURIComponent(query[k])}).join('&')}
  var init={method:method,headers:{'X-Soriq-Token':TOKEN},cache:'no-store',credentials:'omit'};if(body)init.body=body;
  return fetch(path+q,init).then(function(r){
    if(r.status===401){setConn(false,'Invalid token: reload the page (F5)');throw new Error('401')}
    return r.json().then(function(j){if(!r.ok)throw new Error(j.error||('HTTP '+r.status));return j})});
}
function send(method,path,query){return api(method,path,query).catch(function(e){if(String(e.message)!=='401'&&String(e.message)!=='restart')toast('Rejected by the engine: '+e.message);throw e})}

/* ---- sliders qui n'écrasent pas pendant qu'on les tient ---- */
var held=new Set();
function slider(o){ // {min,max,step,value,label,onInput}
  var i=h('input',{type:'range',min:o.min,max:o.max,step:o.step,'aria-label':o.label});i.value=o.value;
  var timer=0,last=null;
  function fill(){var mn=parseFloat(i.min),mx=parseFloat(i.max),f=mx>mn?(parseFloat(i.value)-mn)/(mx-mn):0;i.style.setProperty('--p',(Math.max(0,Math.min(1,f))*100).toFixed(1)+'%')}
  i.fill=fill;
  function flush(){timer=0;if(last!==null){var v=last;last=null;o.onInput(v)}}
  i.lastUser=0;i.addEventListener('input',function(){if(o.snap!==undefined&&Math.abs(parseFloat(i.value)-o.snapTo)<=o.snap)i.value=o.snapTo;fill();held.add(i);i.lastUser=Date.now();last=parseFloat(i.value);if(o.onLive)o.onLive(last);if(!timer)timer=setTimeout(flush,60)});
  var rel=function(){held.delete(i);if(timer){clearTimeout(timer);flush()}};
  i.addEventListener('change',rel);i.addEventListener('blur',rel);i.addEventListener('pointerup',function(){setTimeout(function(){held.delete(i)},300)});
  i.busy=function(){return held.has(i)||document.activeElement===i||Date.now()-i.lastUser<600};   // on laisse la main à l'utilisateur tant qu'il touche le curseur (et un instant après, le temps que le moteur applique)
  i.setValue=function(v){if(!i.busy()){i.value=v;fill()}};
  fill();return i}

/* ---- curseurs en dB sur une échelle commune : −60 → 0 dB sur les 2/3 du bas, 0 → +60 dB (gain) sur le tiers du haut ---- */
var POS_ZERO=480,POS_MAX=720,FDR_LEN=238,FDR_PAD=11;
function dbToPos(d){d=Math.max(-60,Math.min(60,d));return Math.round(d<=0?(d+60)*8:POS_ZERO+d*4)}
function posToDb(p){return p<=POS_ZERO?-60+p/8:(p-POS_ZERO)/4}
function dbFrac(d){d=Math.max(-60,Math.min(60,d));return d>=0?(1-d/60)/3:1/3+(2/3)*(-d/60)}   /* fraction de la hauteur, comptée depuis le haut */
function dbslider(o){ /* {label,onLive(db),onInput(db)} : le curseur interne va de 0 à 720, le texte lu par les lecteurs d'écran est en dB */
  var sl=slider({min:0,max:POS_MAX,step:4,value:POS_ZERO,label:o.label,snap:6,snapTo:POS_ZERO,
    onLive:function(p){var d=posToDb(p);sl.setAttribute('aria-valuetext',fmt(d)+' dB');if(o.onLive)o.onLive(d)},
    onInput:function(p){o.onInput(posToDb(p))}});
  sl.setDb=function(d){sl.setValue(dbToPos(d));if(!sl.busy())sl.setAttribute('aria-valuetext',fmt(d)+' dB')};
  sl.zero=function(){sl.value=POS_ZERO;sl.fill();sl.lastUser=Date.now();sl.setAttribute('aria-valuetext','0,0 dB')};
  sl.setAttribute('aria-valuetext','0,0 dB');
  return sl}
var FDR_LABELS=[60,30,0,-12,-24,-36,-48,-60];
function faderScale(){var sc=h('div',{class:'scale','aria-hidden':'true'});FDR_LABELS.forEach(function(v){var t=h('span',{text:(v>0?'+':'')+String(v).replace('-','−')});t.style.top=(FDR_PAD+dbFrac(v)*FDR_LEN)+'px';if(v>0)t.className='boost';sc.appendChild(t)});return sc}
function faderBox(sl){var box=h('div',{class:'vf vf2'});FDR_LABELS.concat([-6,-18,-30]).forEach(function(v){var t=h('i',{class:'tick'+(v===0?' z':'')});t.style.top=(FDR_PAD+dbFrac(v)*FDR_LEN)+'px';box.appendChild(t)});box.appendChild(sl);return box}
function setVM2(el,d){el.style.height=(Math.max(0,Math.min(60,d+60))/60*66.7).toFixed(1)+'%';el.className=d>-3?'clip':d>-12?'warn':''}
function kebab(s,sfx,host){
  var b=h('button',{class:'btn kebab',type:'button','aria-haspopup':'menu','aria-expanded':'false','aria-label':'Actions: '+s.name+sfx});b.appendChild(icon(['M12 5h.01','M12 12h.01','M12 19h.01'],22));
  var pop=h('div',{class:'popmenu',role:'menu'});pop.hidden=true;
  var sep=sfx?' — ':' ',acts=[renBtn(s,'Rename'+sep+s.name+sfx,host)];if(s.removable)acts.push(rmBtn(s,'Remove'+sep+s.name+sfx));
  function close(){pop.hidden=true;b.setAttribute('aria-expanded','false')}
  acts.forEach(function(a){a.setAttribute('role','menuitem');a.addEventListener('click',close);pop.appendChild(a)});
  b.addEventListener('click',function(e){e.stopPropagation();var open=pop.hidden;closeMenus();if(open){pop.hidden=false;b.setAttribute('aria-expanded','true');acts[0].focus()}});
  pop.addEventListener('keydown',function(e){if(e.key==='Escape'){close();b.focus()}});
  b.closeMenu=close;return h('div',{class:'kebabwrap'},[b,pop])}
function closeMenus(){Array.prototype.forEach.call(document.querySelectorAll('.kebab[aria-expanded=true]'),function(b){b.closeMenu()})}
document.addEventListener('click',function(e){if(!e.target.closest||!e.target.closest('.kebabwrap'))closeMenus()});

/* ---- sources ---- */
var cards=[],srcKey='';
var VOICE_TOGGLES=[['nr_on','Clear voice (AI)','removes noise, voice chat and stream only, +20 ms'],['gate_on','Noise gate','cuts noise between words'],['eq_on','Brighter voice','3-band equalizer'],['comp_on','Even voice','compressor']];
/* préréglages : [nom, voice_on, hauteur (demi-tons), timbre (demi-tons)] — à juger à l’oreille */
var VOICE_PRESETS=[['Normal voice',0,0,0],['Woman',1,6,3],['Deep male',1,-4,-1.5],['Very deep male',1,-8,-3]];
/* [nom, taille, aigus adoucis, pré-délai (ms), quantité] */
var ROOMS=[['Small room',20,60,0,20],['Room',50,50,15,25],['Plate',40,15,0,25],['Large hall',80,45,30,28],['Cathedral',100,35,60,30]];
/* [nom, délai (ms), répétitions (%), quantité (%), aigus adoucis (%)] */
var ECHOES=[['Slapback',120,15,30,40],['Classic',350,35,30,40],['Long dub',600,60,35,55]];
var FX_SLIDERS=[['nr_amount_pct','AI clear voice strength (%)',0,100,5],['voice_pitch_st','Voice: pitch (semitones)',-12,12,.5],['voice_formant_st','Voice: tone (semitones)',-6,6,.5],['reverb_mix_pct','Reverb amount (%)',0,100,5],['reverb_size_pct','Room size (%)',0,100,5],['reverb_damp_pct','Reverb: softer highs (%)',0,100,5],['reverb_predelay_ms','Reverb: delay before the echo (ms)',0,200,5],['echo_time_ms','Echo: time between repeats (ms)',20,1000,10],['echo_feedback_pct','Echo: number of repeats (%)',0,90,5],['echo_mix_pct','Echo amount (%)',0,100,5],['echo_damp_pct','Echo: softer highs (%)',0,100,5],['gate_threshold_db','Noise gate threshold (dBFS)',-80,-10,1],['eq_low_db','Lows (dB)',-18,18,.5],['eq_mid_db','Mids (dB)',-18,18,.5],['eq_high_db','Highs (dB)',-18,18,.5],['comp_threshold_db','Compressor threshold (dBFS)',-60,0,1],['comp_ratio','Compressor ratio (:1)',1,20,.5],['comp_makeup_db','Compressor gain (dB)',0,24,.5]];
function near(a,b){return typeof a==='number'&&Math.abs(a-b)<.01}
var KIND_TXT={app:'App',device:'Device'};
function removeSource(s){send('POST','/v1/sources/'+s.id+'/remove').then(function(){refreshNow();loadCandidates()}).catch(function(){})}
function titleOf(s){var t=h('h3',{text:s.name});if(KIND_TXT[s.kind])t.appendChild(h('span',{class:'kind',text:KIND_TXT[s.kind]}));return t}
/* logo de l'application : le moteur l'extrait des fichiers d'installation ; sans logo, une pastille avec la première lettre */
var iconP={};
function avatar(name,uri){
  var box=h('span',{class:'appico','aria-hidden':'true'});
  function letter(){var ch=Array.from(String(name).trim())[0]||'?';box.textContent=ch.toUpperCase();box.classList.add('ph','pc'+(ch.toUpperCase().charCodeAt(0)%5))}
  function show(u){box.textContent='';box.classList.remove('ph');var im=h('img',{src:u,alt:'',width:'24',height:'24'});im.addEventListener('error',letter);box.appendChild(im)}
  if(uri)show(uri);else letter();
  box.show=show;return box}
/* pictogrammes des périphériques : devinés d'après le nom d'origine (un micro renommé reste un micro) */
function circ(x,y,r){return 'M'+(x-r)+' '+y+'a'+r+' '+r+' 0 1 0 '+2*r+' 0a'+r+' '+r+' 0 1 0 '+(-2*r)+' 0z'}
var GLYPH={
  mic:['M12 3a3 3 0 0 0-3 3v6a3 3 0 0 0 6 0V6a3 3 0 0 0-3-3z','M5 11a7 7 0 0 0 14 0','M12 18v3','M9 21h6'],
  headset:['M4 14v-2a8 8 0 0 1 16 0v2','M4 14h3v5H4z','M17 14h3v5h-3z'],
  speaker:['M7 3h10v18H7z',circ(12,8,1.5),circ(12,15,3)],
  cable:['M9 3v5','M15 3v5','M7 8h10v4a5 5 0 0 1-10 0V8z','M12 17v4'],
  line:['M10 3h4v7h-4z','M8 10h8v3H8z','M12 13v8'],
  webcam:[circ(12,10,6),circ(12,10,2),'M8 21h8','M12 16v5'],
  monitor:['M3 5h18v11H3z','M8 20h8','M12 16v4'],
  card:['M3 7h18v10H3z','M7 11v2','M10 10v4','M13 9v6','M16 11v2'],
  wave:['M2 12h3l2-6 4 12 3-9 2 3h6'],
  pads:['M4 4h7v7H4z','M13 4h7v7h-7z','M4 13h7v7H4z','M13 13h7v7h-7z']};
var GLYPH_LABEL={mic:'mic',headset:'headset',speaker:'speaker',cable:'virtual cable',line:'line input',webcam:'webcam',monitor:'screen',card:'sound card',wave:'test signal',pads:'soundboard'};
function glyphOf(name,kind){
  var n=String(name).toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g,'');
  if(/soundboard|pads?\b/.test(n))return 'pads';
  if(/\bbip\b|\btest\b|\btone\b|\bsinus/.test(n))return 'wave';
  if(/cable|vb-audio|voicemeeter|vaio|virtuel|virtual|loopback|mix stereo|stereo mix|melange stereo/.test(n))return 'cable';
  if(/webcam|camera|\bc9[12]0\b|brio/.test(n))return 'webcam';
  if(/headset|headphone|casque|ecouteur|earbud|earphone|airpods|arctis|cloud (alpha|ii|stinger)/.test(n))return 'headset';
  if(/\bmic\b|micro|fifine|yeti|snowball|\brode\b|shure|at2020|\bsc3\b|nt-usb|\bq2u\b/.test(n))return 'mic';
  if(/speaker|haut-parleur|enceinte|baffle|hp\b|monitor audio/.test(n))return 'speaker';
  if(/\bline\b|ligne|\baux\b|entree|input/.test(n))return 'line';
  if(/hdmi|displayport|nvidia high|\bdisplay\b|ecran|\btv\b|moniteur/.test(n))return 'monitor';
  return kind==='mic'?'mic':'card'}
window.soriqGlyph=glyphOf;   /* fonction pure, exposée pour les tests */
function glyphBox(name,kind){
  var g=glyphOf(name,kind),NS='http'+':'+'//www.w3.org/2000/svg',svg=document.createElementNS(NS,'svg');
  ['viewBox:0 0 24 24','width:18','height:18','fill:none','stroke:currentColor','stroke-width:1.8','stroke-linecap:round','stroke-linejoin:round','focusable:false'].forEach(function(kv){var i=kv.indexOf(':');svg.setAttribute(kv.slice(0,i),kv.slice(i+1))});
  GLYPH[g].forEach(function(d){var p=document.createElementNS(NS,'path');p.setAttribute('d',d);svg.appendChild(p)});
  var box=h('span',{class:'appico dev','aria-hidden':'true','data-glyph':g});box.appendChild(svg);return box}
function sourceIcon(s){
  if(s.kind!=='app')return glyphBox(s.orig_name||s.name,s.kind);
  var box=avatar(s.name,'');
  if(s.has_icon){if(!iconP[s.id])iconP[s.id]=api('GET','/v1/sources/'+s.id+'/icon').then(function(r){return r&&r.icon||''}).catch(function(){return ''});
    iconP[s.id].then(function(u){if(u)box.show(u)})}
  return box}
/* « joue sur un autre processus » : s.other = {key,name} (état du moteur) ; « Basculer » fait capter ce processus par la même piste, réglages intacts */
function otherNote(s){
  var t=h('span',{class:'otxt'}),b=h('button',{class:'btn',type:'button',text:'Switch'}),el=h('div',{class:'othernote',role:'status'},[t,b]);el.hidden=true;var key='';
  b.addEventListener('click',function(){if(!key)return;b.disabled=true;send('POST','/v1/sources/'+s.id+'/switch',{key:key}).then(refreshNow).catch(function(){}).then(function(){b.disabled=false})});
  return {el:el,update:function(src){var o=src.other;if(!o||!o.key){el.hidden=true;key='';return}
    key=o.key;t.textContent='The sound now goes through another process of '+o.name+': this track gets nothing.';b.setAttribute('aria-label','Switch '+src.name+' to the process that is playing');el.hidden=false}}}
function whoOf(s){var k=[],ic=sourceIcon(s);if(ic)k.push(ic);k.push(titleOf(s));if(s.kind==='app')k.push(h('span',{class:'offtag',text:'App closed',title:'The app is closed: the track stays here with its settings, and sound comes through as soon as you relaunch it.'}));return h('div',{class:'who'},k)}
/* renommer : champ de saisie à la place du titre ; Entrée ou clic ailleurs valide, Échap annule */
var focusRn=null;
function restoreFocus(){if(focusRn===null)return;var el=document.querySelector((view==='adv'?'[data-adv-source="':'[data-source="')+focusRn+'"] .kebab');if(el){el.focus();focusRn=null}}
function startRename(s,host){
  var inp=h('input',{type:'text',class:'rn',maxlength:'48','aria-label':'New name for '+s.name,value:s.name}),fin=false;
  function back(){host.textContent='';var w=whoOf(s);while(w.firstChild)host.appendChild(w.firstChild)}
  function end(save){
    if(fin)return;var v=inp.value.trim();
    if(save&&v&&v!==s.name){
      if(new TextEncoder().encode(v).length>64){toast('Name too long: about forty characters at most.');return}
      fin=true;focusRn=s.id;setTimeout(function(){focusRn=null},3000);
      send('POST','/v1/sources/'+s.id+'/rename',{name:v}).then(refreshNow).catch(function(){focusRn=null;back()})}
    else{fin=true;back();var b=host.parentNode.querySelector('.kebab');if(b&&!save)b.focus()}}
  inp.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();end(true)}else if(e.key==='Escape'){e.preventDefault();end(false)}});
  inp.addEventListener('blur',function(){end(true)});
  host.textContent='';host.appendChild(inp);inp.focus();inp.select()}
function renBtn(s,aria,host){var b=h('button',{class:'btn rm rnbtn',type:'button','aria-label':aria});b.appendChild(icon(['M4 20h4l10-10-4-4L4 16z','M13 7l4 4'],16));b.appendChild(h('span',{class:'t',text:'Rename'}));b.addEventListener('click',function(){startRename(s,host)});return b}
function rmBtn(s,aria){var b=h('button',{class:'btn rm',type:'button','aria-label':aria});b.appendChild(icon(['M6 6l12 12','M18 6L6 18'],16));b.appendChild(h('span',{class:'t',text:'Remove'}));b.addEventListener('click',function(){removeSource(s)});return b}
/* ---- égaliseur de piste (applications et périphériques) : 5 bandes, courbe calculée avec les mêmes formules que le moteur ---- */
var TEQ_BANDS=[['Bass',40,300,100],['Low mids',100,800,250],['Mids',400,3000,1000],['Presence',1500,8000,4000],['Highs',4000,16000,10000]];
var TEQ_SR=48000,TEQ_MAX=12;
/* [nom, gains en dB des 5 bandes] : chaque préréglage remet aussi les fréquences par défaut et baisse le gain d’entrée de la moitié du plus gros boost (sinon ça sature) */
var TEQ_PRESETS=[['Flat',[0,0,0,0,0]],['Bass boost',[8,3,0,0,0]],['Bass + highs',[6,1,-2,1,5]],['Brighter voice',[-3,-1,2,4,1]],['Game / footsteps',[1,-3,0,5,2]],['Cinema',[5,0,-1,2,4]],['Soft music',[2,1,0,-2,-3]],['As before: music, game',[8,0,0,0,4],0],['As before: alerts, Windows sounds',[0,0,0,0,4],0]];
function presetPre(d){return d.length>2?d[2]:teqPre(d[1])}
function teqPre(g){return 0-Math.min(6,Math.round(Math.max(0,Math.max.apply(null,g)))/2)}
function teqCoef(i,hz,db){
  var b=TEQ_BANDS[i];hz=Math.min(Math.max(hz,b[1]),Math.min(b[2],TEQ_SR*.45));db=Math.min(Math.max(db,-TEQ_MAX),TEQ_MAX);
  var A=Math.pow(10,db/40),w=2*Math.PI*hz/TEQ_SR,c=Math.cos(w),sn=Math.sin(w),B0,B1,B2,A0,A1,A2,al,t;
  if(i===0||i===4){al=sn/Math.SQRT2;t=2*Math.sqrt(A)*al;
    if(i===0){B0=A*((A+1)-(A-1)*c+t);B1=2*A*((A-1)-(A+1)*c);B2=A*((A+1)-(A-1)*c-t);A0=(A+1)+(A-1)*c+t;A1=-2*((A-1)+(A+1)*c);A2=(A+1)+(A-1)*c-t}
    else{B0=A*((A+1)+(A-1)*c+t);B1=-2*A*((A-1)+(A+1)*c);B2=A*((A+1)+(A-1)*c-t);A0=(A+1)-(A-1)*c+t;A1=2*((A-1)-(A+1)*c);A2=(A+1)-(A-1)*c-t}}
  else{al=sn/2;B0=1+al*A;B1=-2*c;B2=1-al*A;A0=1+al/A;A1=-2*c;A2=1-al/A}
  return [B0/A0,B1/A0,B2/A0,A1/A0,A2/A0]}
function teqResp(db,hz,f){ /* réponse totale en dB à la fréquence f (Hz) */
  var w=2*Math.PI*f/TEQ_SR,c1=Math.cos(w),s1=Math.sin(w),c2=Math.cos(2*w),s2=Math.sin(2*w),tot=0;
  for(var i=0;i<5;i++){var k=teqCoef(i,hz[i],db[i]),nr=k[0]+k[1]*c1+k[2]*c2,ni=-(k[1]*s1+k[2]*s2),dr=1+k[3]*c1+k[4]*c2,di=-(k[3]*s1+k[4]*s2);tot+=10*Math.log(((nr*nr+ni*ni)/(dr*dr+di*di)))/Math.LN10}
  return tot}
window.soriqTeq=teqResp;
function hzTxt(f){return f>=1000?String(Math.round(f/10)/100)+' kHz':Math.round(f)+' Hz'}
function hzPos(i,f){var b=TEQ_BANDS[i];return Math.round(1000*Math.log(Math.max(b[1],Math.min(b[2],f))/b[1])/Math.log(b[2]/b[1]))}
function hzOf(i,pos){var b=TEQ_BANDS[i];return Math.round(b[1]*Math.pow(b[2]/b[1],pos/1000))}
function buildTeq(s,adv){
  var id=s.id,t={st:{on:false,pre:0,db:[0,0,0,0,0],hz:[100,250,1000,4000,10000]},bands:[],fr:[],pre:[]},sfx=' — '+s.name+(adv?' (advanced view)':'');
  function sendT(q){send('POST','/v1/sources/'+id+'/teq',q).catch(function(){})}
  var tog=h('button',{class:'btn',type:'button','aria-pressed':'false','aria-label':'Equalizer, on or off'+sfx,text:'On'});
  tog.addEventListener('click',function(){send('POST','/v1/sources/'+id+'/teq',{teq_on:'toggle'}).then(refreshNow).catch(function(){})});
  /* courbe : 20 Hz → 20 kHz (échelle log), ±15 dB */
  var NS='http'+':'+'//www.w3.org/2000/svg',W=320,H=100;
  function el(tag,at){var e=document.createElementNS(NS,tag);for(var k in at)e.setAttribute(k,at[k]);return e}
  function X(f){return W*Math.log(f/20)/Math.log(1000)}function Y(d){return H/2-Math.max(-15,Math.min(15,d))/15*(H/2)}
  var svg=el('svg',{viewBox:'0 0 '+W+' '+H,class:'teqcurve',role:'img','aria-label':'Equalizer curve'});
  [-12,-6,6,12].forEach(function(d){svg.appendChild(el('path',{class:'g',d:'M0 '+Y(d).toFixed(1)+'H'+W}))});
  svg.appendChild(el('path',{class:'z',d:'M0 '+Y(0).toFixed(1)+'H'+W}));
  [[100,'100 Hz'],[1000,'1 kHz'],[10000,'10 kHz']].forEach(function(g){svg.appendChild(el('path',{class:'g',d:'M'+X(g[0]).toFixed(1)+' 0V'+H}));var tx=el('text',{x:(X(g[0])+3).toFixed(1),y:H-3});tx.textContent=g[1];svg.appendChild(tx)});
  [12,-12].forEach(function(d){var tx=el('text',{x:3,y:(Y(d)+(d>0?10:-3)).toFixed(1)});tx.textContent=(d>0?'+':'−')+'12 dB';svg.appendChild(tx)});
  var path=el('path',{class:'c',d:''});svg.appendChild(path);
  var dots=[0,1,2,3,4].map(function(){var c=el('circle',{r:3.5,cx:0,cy:0});svg.appendChild(c);return c});
  var lastLab='';
  t.draw=function(){
    var st=t.st,N=96,d='';
    for(var k=0;k<=N;k++){var f=20*Math.pow(1000,k/N);d+=(k?'L':'M')+X(f).toFixed(1)+' '+Y(teqResp(st.db,st.hz,f)).toFixed(1)}
    path.setAttribute('d',d);
    dots.forEach(function(c,i){c.setAttribute('cx',X(st.hz[i]).toFixed(1));c.setAttribute('cy',Y(st.db[i]).toFixed(1))});
    svg.setAttribute('class','teqcurve'+(st.on?'':' off'));
    var lab=st.on?'Equalizer curve: '+TEQ_BANDS.map(function(b,i){return b[0]+' '+fmt(st.db[i])}).join(', ')+' dB':'Equalizer off (dotted curve: what it would do once on)';
    if(lab!==lastLab){lastLab=lab;svg.setAttribute('aria-label',lab)}};
  /* 5 curseurs verticaux */
  var bandsRow=h('div',{class:'teqbands'});
  TEQ_BANDS.forEach(function(b,i){
    var val=h('span',{class:'db',text:'0,0'}),hz=h('span',{class:'hz',text:hzTxt(b[3])}),key='teq_b'+(i+1)+'_db';
    var sl=slider({min:-TEQ_MAX,max:TEQ_MAX,step:.5,value:0,label:b[0]+' (dB)'+sfx,onLive:function(v){t.st.db[i]=v;t.st.on=true;val.textContent=fmt(v);t.draw()},onInput:function(v){var q={teq_on:1};q[key]=v;sendT(q)}});
    sl.setAttribute('aria-orientation','vertical');
    sl.addEventListener('dblclick',function(){sl.value=0;sl.fill();sl.lastUser=Date.now();t.st.db[i]=0;val.textContent=fmt(0);t.draw();var q={};q[key]=0;sendT(q)});
    bandsRow.appendChild(h('div',{class:'fcol'},[h('span',{class:'lab',text:b[0]}),h('div',{class:'vf'},[sl]),val,hz]));
    t.bands.push({sl:sl,val:val,hz:hz})});
  /* gain d’entrée */
  var pval=h('span',{class:'val',text:'0,0 dB'});
  var psl=slider({min:-12,max:6,step:.5,value:0,label:'Equalizer input gain (dB)'+sfx,onLive:function(v){t.st.pre=v;pval.textContent=numTxt(v,'dB')},onInput:function(v){sendT({teq_on:1,teq_preamp_db:v})}});
  psl.addEventListener('dblclick',function(){psl.value=0;psl.fill();psl.lastUser=Date.now();t.st.pre=0;pval.textContent=numTxt(0,'dB');sendT({teq_preamp_db:0})});
  var preRow=h('div',{class:'row'},[h('label',{text:'Input gain'}),psl,pval,h('span')]);
  /* fréquences des bandes */
  var det=h('details',null,[h('summary',{text:'Band frequencies'})]);
  TEQ_BANDS.forEach(function(b,i){
    var val=h('span',{class:'val',text:hzTxt(b[3])}),key='teq_b'+(i+1)+'_hz';
    var sl=slider({min:0,max:1000,step:1,value:hzPos(i,b[3]),label:'Frequency: '+b[0]+sfx,onLive:function(v){var f=hzOf(i,v);t.st.hz[i]=f;t.st.on=true;val.textContent=hzTxt(f);t.bands[i].hz.textContent=hzTxt(f);t.draw()},onInput:function(v){var q={teq_on:1};q[key]=hzOf(i,v);sendT(q)}});
    sl.addEventListener('dblclick',function(){sl.value=hzPos(i,b[3]);sl.lastUser=Date.now();t.st.hz[i]=b[3];val.textContent=hzTxt(b[3]);t.bands[i].hz.textContent=hzTxt(b[3]);t.draw();var q={};q[key]=b[3];sendT(q)});
    det.appendChild(h('div',{class:'row'},[h('label',{text:b[0]}),sl,val,h('span')]));t.fr.push({sl:sl,val:val})});
  /* préréglages */
  var pre=h('div',{class:'fx teqpre'});
  TEQ_PRESETS.forEach(function(d){
    var b=h('button',{class:'btn',type:'button','aria-pressed':'false','aria-label':'Equalizer preset: '+d[0]+sfx,text:d[0]});
    b.addEventListener('click',function(){var q={teq_on:d[1].some(function(g){return g!==0})?1:0,teq_preamp_db:presetPre(d)};d[1].forEach(function(g,i){q['teq_b'+(i+1)+'_db']=g;q['teq_b'+(i+1)+'_hz']=TEQ_BANDS[i][3]});send('POST','/v1/sources/'+id+'/teq',q).then(refreshNow).catch(function(){})});
    pre.appendChild(b);t.pre.push({btn:b,d:d})});
  t.root=h('div',{class:'teq','data-teq':String(id)+(adv?'-adv':'')},[
    h('div',{class:'teqhead'},[h('span',{class:'hint nomargin',text:'Applies to headphones, voice chat and stream. Double-click: back to zero.'}),tog]),
    svg,bandsRow,preRow,det,h('p',{class:'fxh',text:'Presets'}),pre]);
  t.update=function(e){
    var st=t.st;st.on=!!e.teq_on;tog.setAttribute('aria-pressed',st.on?'true':'false');tog.classList.toggle('on',st.on);
    t.bands.forEach(function(o,i){var v=e['teq_b'+(i+1)+'_db'],f=e['teq_b'+(i+1)+'_hz'];
      o.sl.setValue(v);if(!o.sl.busy()){st.db[i]=v;o.val.textContent=fmt(v)}
      var q=t.fr[i];q.sl.setValue(hzPos(i,f));if(!q.sl.busy()){st.hz[i]=f;q.val.textContent=hzTxt(f);o.hz.textContent=hzTxt(f)}});
    psl.setValue(e.teq_preamp_db);if(!psl.busy()){st.pre=e.teq_preamp_db;pval.textContent=numTxt(e.teq_preamp_db,'dB')}
    t.pre.forEach(function(p){var flat=p.d[1].every(function(g){return g===0}),on=(st.on||flat)&&p.d[1].every(function(g,i){return near(st.db[i],g)&&near(st.hz[i],TEQ_BANDS[i][3])})&&near(st.pre,presetPre(p.d));
      p.btn.setAttribute('aria-pressed',on?'true':'false');p.btn.classList.toggle('on',on)});
    t.draw()};
  t.draw();return t}
var MUTE_ICON=['M4 9h4l5-4v14l-5-4H4z','M17 9l4 6','M21 9l-4 6'];
var SCALE=[12,0,-12,-24,-36,-48,-60];
function meterScale(vals,lo,hi,pad,len){vals=vals||SCALE;lo=lo===undefined?-60:lo;hi=hi===undefined?12:hi;pad=pad===undefined?11:pad;len=len||178;
  var sc=h('div',{class:'scale','aria-hidden':'true'});vals.forEach(function(v){var t=h('span',{text:(v>0?'+':'')+String(v).replace('-','−')});t.style.top=(pad+(1-(v-lo)/(hi-lo))*len)+'px';sc.appendChild(t)});return sc}
var DOCK_SCALE=[0,-6,-12,-18,-24,-36,-60];
function cardHead(s){var who=whoOf(s);return h('div',{class:'cardhead'},[who,kebab(s,'',who)])}
function fxGroup(k){return /^(nr_|voice_)/.test(k)?'Voice':/^reverb_/.test(k)?'Reverb':/^echo_/.test(k)?'Echo':/^gate_/.test(k)?'Noise gate':/^eq_/.test(k)?'Equalizer':'Compressor'}
/* interrupteur « M’entendre avec… » : carte (vue simple), chaîne d’effets (vue avancée) et page Voix s’en servent */
function monitorSwitch(src,key,label,desc,reg){
  var b=h('button',{class:'mswitch',type:'button','aria-pressed':'false'},[h('span',{class:'mtrack','aria-hidden':'true'},[h('i')]),h('span',{class:'mtxt'},[h('b',{text:label}),h('small',{text:desc})])]);
  b.addEventListener('click',function(){var q={};q[key]='toggle';send('POST','/v1/sources/'+src.id+'/fx',q).then(refreshNow).catch(function(){})});
  reg[key]=b;return b}
function buildCard(s){
  var c={id:s.id,fx:!!s.fx,samples:null};
  var meter=h('i'),lvl=h('span',{class:'db',text:'−∞'});
  var on=s.kind==='app'?otherNote(s):null;var root=h('div',{class:'card chan','data-source':String(s.id)},on?[cardHead(s),on.el]:[cardHead(s)]);
  c.meter=meter;c.lvl=lvl;c.root=root;c.other=on;
  var body=h('div',{class:'chbody'}),muteRow=h('div',{class:'mutes'});
  body.appendChild(h('div',{class:'fcol metcol'},[h('span',{class:'lab',text:'Input'}),h('div',{class:'metwrap mw2'},[h('div',{class:'vm vm2','aria-hidden':'true'},[meter]),faderScale()]),lvl]));
  function pair(kind,label,dbKey,muteKey,apiDb,apiMute,glyph){
    var val=h('span',{class:'db'}),mute=h('button',{class:'btn danger mutebtn','aria-pressed':'false','aria-label':'Mute: '+label,title:'Mute: '+label,type:'button'});
    mute.glyph=glyph;mute.ic=icon(glyph,18);mute.appendChild(mute.ic);mute.t=h('span',{text:label});mute.appendChild(mute.t);
    function push(d){var q={};q[apiDb]=d;send('POST','/v1/sources/'+s.id+'/sends',q).catch(function(){})}
    var sl=dbslider({label:label+' — '+s.name,onLive:function(d){val.textContent=fmt(d)+' dB'},onInput:push});
    sl.setAttribute('aria-orientation','vertical');
    sl.addEventListener('dblclick',function(){sl.zero();val.textContent='0,0 dB';push(0)});
    mute.addEventListener('click',function(){var q={};q[apiMute]='toggle';send('POST','/v1/sources/'+s.id+'/sends',q).then(refreshNow).catch(function(){})});
    body.appendChild(h('div',{class:'fcol'},[h('span',{class:'lab',text:label}),faderBox(sl),val]));muteRow.appendChild(mute);
    c[kind]={sl:sl,val:val,mute:mute,dbKey:dbKey,muteKey:muteKey};
  }
  pair('head','Headphones','head_db','head_mute','head_db','head_mute',GLYPH.headset);
  pair('stream','Voice chat','stream_db','stream_mute','stream_db','stream_mute',STREAM_ICON);
  root.appendChild(body);root.appendChild(muteRow);c.route=routeRow(s,'');root.appendChild(c.route);
  var more=null;
  if(s.teq){c.teq=buildTeq(s,false);root.appendChild(h('details',{class:'teqbox','data-keep':'teq'+s.id},[h('summary',{text:'Equalizer'}),c.teq.root]))}
  if(s.fx){
    c.tog={};c.pre=[];
    var VT_ICO={nr_on:ICO_NR,gate_on:ICO_GATE,eq_on:MIX_ICON,comp_on:ICO_COMP,reverb_on:ICO_REV,echo_on:ICO_ECHO};
    function fxSend(q){send('POST','/v1/sources/'+s.id+'/fx',q).then(refreshNow).catch(function(){})}
    function tiles(list){var w=h('div',{class:'vtiles'});
      list.forEach(function(t){var b=h('button',{class:'btn vtile',type:'button','aria-pressed':'false',title:t[2]||''},[icon(VT_ICO[t[0]],22),h('span',{text:t[1]})]);
        b.addEventListener('click',function(){var q={};q[t[0]]='toggle';fxSend(q)});w.appendChild(b);c.tog[t[0]]=b});return w}
    function presets(host,label,hint,defs,cls,toQuery,isOn){host.appendChild(h('p',{class:'fxh'},[document.createTextNode(label),hint?h('small',{text:' · '+hint}):document.createTextNode('')]));var w=h('div',{class:cls});
      defs.forEach(function(d){var b=h('button',{class:'btn',type:'button','aria-pressed':'false',text:d[0]});
        b.addEventListener('click',function(){fxSend(toQuery(d))});w.appendChild(b);c.pre.push({btn:b,d:d,isOn:isOn})});host.appendChild(w)}
    /* les quatre réglages de base, toujours sous les yeux */
    root.appendChild(h('p',{class:'fxh',text:'My voice'}));root.appendChild(tiles(VOICE_TOGGLES));
    more=h('details',{class:'fxmore','data-keep':'fx'+s.id},[h('summary',{text:'Mic effects and settings'})]);
    /* trois onglets : voix, ambiance, réglages fins */
    var tabs=h('div',{class:'fxtabs',role:'tablist','aria-label':'Mic effects'}),panels={};
    var FXTABS=[['voix','Voice'],['amb','Ambience'],['fin','Fine tuning']];
    function pickTab(k,focus){FXTABS.forEach(function(t){var on=t[0]===k,bt=tabs.querySelector('[data-t="'+t[0]+'"]');bt.setAttribute('aria-selected',on?'true':'false');bt.tabIndex=on?0:-1;panels[t[0]].hidden=!on;if(on&&focus)bt.focus()});try{localStorage.setItem('soriq-fxtab',k)}catch(e){}}
    FXTABS.forEach(function(t,i){var bt=h('button',{type:'button',role:'tab','data-t':t[0],id:'fxt-'+s.id+'-'+t[0],'aria-controls':'fxp-'+s.id+'-'+t[0],'aria-selected':'false',tabindex:'-1',text:t[1]});
      bt.addEventListener('click',function(){pickTab(t[0])});
      bt.addEventListener('keydown',function(e){var d=e.key==='ArrowRight'?1:e.key==='ArrowLeft'?-1:0;if(!d)return;e.preventDefault();pickTab(FXTABS[(i+d+FXTABS.length)%FXTABS.length][0],true)});tabs.appendChild(bt);
      panels[t[0]]=h('div',{class:'fxpanel',role:'tabpanel',id:'fxp-'+s.id+'-'+t[0],'aria-labelledby':'fxt-'+s.id+'-'+t[0]});panels[t[0]].hidden=true});
    more.appendChild(tabs);FXTABS.forEach(function(t){more.appendChild(panels[t[0]])});
    /* onglet Voix */
    var pv=panels.voix;
    presets(pv,'Change voice','voice chat and stream only, +50 ms while on',VOICE_PRESETS,'pgrid',
      function(d){return {voice_on:d[1],voice_pitch_st:d[2],voice_formant_st:d[3]}},
      function(d,f){return d[1]?(f.voice_on&&near(f.voice_pitch_st,d[2])&&near(f.voice_formant_st,d[3])):!f.voice_on});
    pv.appendChild(monitorSwitch(s,'fx_voice_monitor_on','Hear my voice','In your headphones too, instead of your direct voice: your headphones lag by 50 ms while this is on.',c.tog));
    var cal=h('div',{class:'calib'});cal.hidden=true;c.cal=cal;
    var calBtn=h('button',{class:'btn calbtn',type:'button',text:'Tune the noise gate for my mic'});calBtn.addEventListener('click',function(){startCalib(c)});c.calBtn=calBtn;
    pv.appendChild(calBtn);pv.appendChild(cal);
    /* onglet Ambiance */
    var pa=panels.amb;
    pa.appendChild(h('p',{class:'fxh'},[document.createTextNode('Ambience'),h('small',{text:' · every effect that is on can be heard in voice chat and stream'})]));
    pa.appendChild(tiles([['reverb_on','Reverb','room echo: heard in voice chat and stream'],['echo_on','Echo','repeats: heard in voice chat and stream']]));
    presets(pa,'Room type','turns reverb on',ROOMS,'pills',
      function(d){return {reverb_on:1,reverb_size_pct:d[1],reverb_damp_pct:d[2],reverb_predelay_ms:d[3],reverb_mix_pct:d[4]}},
      function(d,f){return f.reverb_on&&near(f.reverb_size_pct,d[1])&&near(f.reverb_damp_pct,d[2])&&near(f.reverb_predelay_ms,d[3])&&near(f.reverb_mix_pct,d[4])});
    presets(pa,'Echo type','turns echo on',ECHOES,'pills',
      function(d){return {echo_on:1,echo_time_ms:d[1],echo_feedback_pct:d[2],echo_mix_pct:d[3],echo_damp_pct:d[4]}},
      function(d,f){return f.echo_on&&near(f.echo_time_ms,d[1])&&near(f.echo_feedback_pct,d[2])&&near(f.echo_mix_pct,d[3])&&near(f.echo_damp_pct,d[4])});
    pa.appendChild(monitorSwitch(s,'fx_monitor_on','Hear echo and reverb','In your headphones too (your direct voice stays instant).',c.tog));
    /* onglet Réglages fins : des curseurs rangés par effet */
    var pf=panels.fin;c.fxs={};var gbar=h('div',{class:'pills fxgroups',role:'group','aria-label':'Pick an effect to adjust'}),gpan={},gorder=[];
    pf.appendChild(gbar);
    FX_SLIDERS.forEach(function(f){var g=fxGroup(f[0]);
      if(!gpan[g]){gorder.push(g);gpan[g]=h('div',{class:'fxgrp','data-g':g});gpan[g].hidden=true;pf.appendChild(gpan[g])}
      var val=h('span',{class:'val'});var sl=slider({min:f[2],max:f[3],step:f[4],value:0,label:f[1],onLive:function(v){val.textContent=String(v).replace('-','−')},onInput:function(v){var q={};q[f[0]]=v;send('POST','/v1/sources/'+s.id+'/fx',q).catch(function(){})}});
      gpan[g].appendChild(h('div',{class:'frow'},[h('div',{class:'frhead'},[h('label',{text:f[1]}),val]),sl]));c.fxs[f[0]]={sl:sl,val:val}});
    function pickGroup(g){gorder.forEach(function(x){gpan[x].hidden=x!==g;gbar.querySelector('[data-g="'+x+'"]').setAttribute('aria-pressed',x===g?'true':'false')});try{localStorage.setItem('soriq-fxgrp',g)}catch(e){}}
    gorder.forEach(function(g){var bt=h('button',{class:'btn',type:'button','data-g':g,'aria-pressed':'false',text:g});bt.addEventListener('click',function(){pickGroup(g)});gbar.appendChild(bt)});
    var wg=gorder[0];try{wg=localStorage.getItem('soriq-fxgrp')||wg}catch(e){}if(!gpan[wg])wg=gorder[0];pickGroup(wg);
    var wanted='voix';try{wanted=localStorage.getItem('soriq-fxtab')||'voix'}catch(e){}if(!panels[wanted])wanted='voix';pickTab(wanted);
    root.appendChild(more);
  }
  /* un tiroir ouvert ou fermé le reste (au prochain lancement aussi) */
  Array.prototype.forEach.call(root.querySelectorAll('details[data-keep]'),function(d){var k='soriq-open-'+d.getAttribute('data-keep').replace(/\d+$/,'');var v=null;try{v=localStorage.getItem(k)}catch(e){}if(v==='1')d.open=true;d.addEventListener('toggle',function(){try{localStorage.setItem(k,d.open?'1':'0')}catch(e){}})});
  c.root=root;return c}
function updateCard(c,s){
  paintRoute(c.route,s);c.root.classList.toggle('off',!!s.offline);c.root.classList.toggle('unplug',!!s.lost);if(c.other)c.other.update(s);
  setVM2(c.meter,srcDb(s));c.lvl.textContent=srcDb(s)<=-90?'−∞':srcDb(s).toFixed(0).replace('-','−');
  [['head','head_db','head_mute'],['stream','stream_db','stream_mute']].forEach(function(p){var o=c[p[0]];o.sl.setDb(s[p[1]]);if(!o.sl.busy()){o.val.textContent=fmt(s[p[1]])+' dB'}o.mute.setAttribute('aria-pressed',s[p[2]]?'true':'false');var cut=!!s[p[2]];if(o.mute.cut!==cut){o.mute.cut=cut;var ni=icon(cut?MUTE_ICON:o.mute.glyph,18);o.mute.replaceChild(ni,o.mute.ic);o.mute.ic=ni}});
  if(c.teq&&s.teq)c.teq.update(s.teq);
  if(c.fx&&s.fx){for(var k in c.tog)c.tog[k].setAttribute('aria-pressed',s.fx[k]?'true':'false'),c.tog[k].classList.toggle('on',!!s.fx[k]);
    c.pre.forEach(function(p){var on=!!p.isOn(p.d,s.fx);p.btn.setAttribute('aria-pressed',on?'true':'false');p.btn.classList.toggle('on',on)});
    for(var f in c.fxs){var o=c.fxs[f];o.sl.setValue(s.fx[f]);if(!o.sl.busy())o.val.textContent=String(s.fx[f]).replace('-','−')}}
  if(c.samples)c.samples.push(srcDb(s))}
/* ---- tuile « + » du Mixeur : ajouter une application ou un périphérique sans passer par la page Sources ---- */
var addTileEl=null,pick=null;
function addTile(){
  if(addTileEl)return addTileEl;
  addTileEl=h('button',{class:'addtile',type:'button'},[icon(['M12 5v14','M5 12h14'],64),h('b',{text:'Add a source'}),h('small',{text:'App, game or audio device'})]);
  addTileEl.addEventListener('click',openPick);return addTileEl}
function closePick(){
  if(!pick)return;clearInterval(pick.timer);document.removeEventListener('keydown',pick.keys,true);pick.root.remove();pick=null;
  if(addTileEl&&document.body.contains(addTileEl))addTileEl.focus()}
function openPick(){
  if(pick)return;
  var mode='app',seq=0,lastKey='',list=h('div',{class:'addlist',role:'list','aria-live':'polite'}),help=h('p',{class:'hint'});
  var bApp=h('button',{class:'btn',type:'button','aria-pressed':'true',text:'App or game'}),bDev=h('button',{class:'btn',type:'button','aria-pressed':'false',text:'Audio device'});
  var close=h('button',{class:'btn',type:'button',text:'Close'});
  var panel=h('div',{class:'pickpanel',role:'dialog','aria-modal':'true','aria-labelledby':'pick-title'},[h('h2',{id:'pick-title',text:'Add a source'}),h('div',{class:'pills pickmode',role:'group','aria-label':'Source type'},[bApp,bDev]),help,list,h('div',{class:'pickfoot'},[close])]);
  var root=h('div',{class:'pickwrap'},[panel]);document.body.appendChild(root);
  var HELP={app:'Apps that are playing sound show up here. Launch Spotify, Discord or your game.',dev:'A mic, a virtual cable, a sound card: Soriq reads it and mixes it like the other sources.'};
  function load(silent){
    var mine=++seq,app=mode==='app';help.textContent=HELP[mode];
    api('GET',app?'/v1/apps':'/v1/devices').then(function(r){
      if(mine!==seq||!pick)return;
      var items=app?r.apps:r.devices,key=mode+JSON.stringify(items.map(function(c){return[c.key,c.name,c.added,c.active]}));
      if(key===lastKey&&list.childNodes.length)return;lastKey=key;
      var fk=document.activeElement&&document.activeElement.dataset?document.activeElement.dataset.ckey:'';
      list.textContent='';
      if(!items.length){list.appendChild(h('div',{class:'empty',text:app?'No app is playing sound right now.':'No audio device found.'}));return}
      items.forEach(function(c){
        var b=h('button',{class:'btn',type:'button','aria-label':(c.added?'Already added: ':'Add ')+c.name,text:c.added?'Already added':'Add'});b.dataset.ckey=c.key;
        if(c.added)b.disabled=true;
        b.addEventListener('click',function(){b.disabled=true;send('POST','/v1/sources/add',{kind:app?'app':'device',key:c.key,name:c.name}).then(function(){refreshNow();loadCandidates(true);closePick()}).catch(function(){b.disabled=false})});
        var sub=app?(c.active?'playing sound':'silent'):(c.active?'available':'inactive');
        list.appendChild(h('div',{class:'addrow',role:'listitem'},[h('div',{class:'who'},[app?avatar(c.name,c.icon||''):glyphBox(c.name,'device'),h('div',null,[h('b',{text:c.name}),h('small',{class:c.active?'live':'idle',text:sub})])]),h('div',{class:'addact'},[b])]))});
      if(fk){var again=list.querySelector('[data-ckey="'+fk.replace(/"/g,'')+'"]');if(again&&!again.disabled)again.focus()}
    }).catch(function(e){if(silent===true||mine!==seq||String(e.message)==='401')return;list.textContent='';lastKey='';list.appendChild(h('div',{class:'empty',text:'List unavailable right now: '+e.message}))})}
  function setMode(m){mode=m;lastKey='';bApp.setAttribute('aria-pressed',m==='app'?'true':'false');bDev.setAttribute('aria-pressed',m==='dev'?'true':'false');load()}
  bApp.addEventListener('click',function(){setMode('app')});bDev.addEventListener('click',function(){setMode('dev')});close.addEventListener('click',closePick);
  root.addEventListener('mousedown',function(e){if(e.target===root)closePick()});
  var keys=function(e){
    if(e.key==='Escape'){e.preventDefault();e.stopPropagation();closePick();return}
    if(e.key!=='Tab')return;
    var f=[].slice.call(panel.querySelectorAll('button:not([disabled])'));if(!f.length)return;
    var first=f[0],last=f[f.length-1];
    if(!panel.contains(document.activeElement)){e.preventDefault();first.focus()}
    else if(e.shiftKey&&document.activeElement===first){e.preventDefault();last.focus()}
    else if(!e.shiftKey&&document.activeElement===last){e.preventDefault();first.focus()}};
  document.addEventListener('keydown',keys,true);
  pick={root:root,keys:keys,timer:setInterval(function(){if(!document.hidden)load(true)},2000)};
  load();bApp.focus()}

/* pistes de la veille : ce sont de vraies cartes (voir « offline » dans l'état) même si le programme est fermé ; elles se rebranchent toutes seules */
function renderSources(list){
  var key=list.map(function(s){return s.id+':'+s.name+':'+(s.fx?1:0)+(s.teq?1:0)+(s.has_icon?1:0)}).join('|');
  if(key!==srcKey){srcKey=key;var box=$('sources');box.textContent='';cards=list.map(buildCard);cards.forEach(function(c){box.appendChild(c.root)});restoreFocus();
    if(!list.length)box.appendChild(h('div',{class:'empty',text:'No source: the engine found no mic.'}));
    box.appendChild(addTile())}
  list.forEach(function(s,i){updateCard(cards[i],s)})}

/* ---- page Sources : liste des sources actives ---- */
var actKey='',actRows=[];
function renderActive(list){
  var box=$('active-list'),key=list.map(function(s){return s.id+':'+s.name+':'+(s.removable?1:0)}).join('|');
  if(key!==actKey){actKey=key;box.textContent='';
    actRows=list.map(function(s){
      var fill=h('i'),val=h('span',{class:'db',text:'−∞ dB'});
      var act=h('div',{class:'addact'});if(s.removable)act.appendChild(rmBtn(s,'Remove '+s.name));
      box.appendChild(h('div',{class:'addrow arow',role:'listitem'},[h('div',{class:'who'},[sourceIcon(s),h('div',{class:'arow-main'},[h('b',{text:s.name}),h('div',{class:'arow-meter'},[h('div',{class:'hm','aria-hidden':'true'},[fill]),val])])]),act]));
      return {fill:fill,val:val}});
    if(!list.length)box.appendChild(h('div',{class:'empty',text:'No source yet.'}))}
  list.forEach(function(s,i){var o=actRows[i];if(!o)return;var d=srcDb(s);o.fill.style.width=(100-Math.max(0,Math.min(100,(d+60)/60*100))).toFixed(1)+'%';o.val.textContent=d<=-90?'−∞ dB':String(Math.round(d)).replace('-','−')+' dB'})}

/* ---- calibration du gate ---- */
function quant(a,q){var b=a.slice().sort(function(x,y){return x-y});return b[Math.min(b.length-1,Math.floor(q*b.length))]}
function startCalib(c){
  if(c.running)return;c.running=true;c.calBtn.disabled=true;c.cal.hidden=false;c.cal.textContent='';
  var msg=h('p',{class:'big'}),sub=h('p'),bar=h('div',{class:'bar'},[h('i')]);c.cal.appendChild(msg);c.cal.appendChild(sub);c.cal.appendChild(bar);
  function phase(text,subtext,ms,done){msg.textContent=text;sub.textContent=subtext;c.samples=[];var t0=Date.now();
    var iv=setInterval(function(){var f=Math.min(1,(Date.now()-t0)/ms);bar.firstChild.style.width=(f*100)+'%';if(f>=1){clearInterval(iv);var s=c.samples;c.samples=null;done(s)}},50)}
  function end(){c.running=false;c.calBtn.disabled=false}
  phase('1/2 · Stay quiet…','Stay silent for 3 seconds: I’m measuring the noise in your room.',3000,function(silence){
    phase('2/2 · Talk like on stream','Say a normal sentence for 4 seconds.',4000,function(speech){
      var noise=quant(silence,.95),voice=quant(speech,.9);bar.hidden=true;
      if(silence.length<5||speech.length<5){msg.textContent='Couldn’t measure';sub.textContent='The engine is not answering fast enough. Try again.';end();return}
      if(voice-noise<10){msg.textContent='Not enough difference';sub.textContent='Silence: '+noise.toFixed(0).replace('-','−')+' dBFS, voice: '+voice.toFixed(0).replace('-','−')+' dBFS. Speak louder or move closer to the mic, then try again.';end();return}
      var thr=Math.max(-80,Math.min(-20,Math.round(noise+(voice-noise)*.5)));
      send('POST','/v1/sources/'+c.id+'/fx',{gate_threshold_db:thr,gate_on:1}).then(function(){
        msg.textContent='Noise gate set to '+String(thr).replace('-','−')+' dBFS';sub.textContent='Measured silence: '+noise.toFixed(0).replace('-','−')+' dBFS · your voice: '+voice.toFixed(0).replace('-','−')+' dBFS. It is now on.';refreshNow()}).catch(function(){msg.textContent='Setting rejected';sub.textContent='The engine did not accept the value.'}).then(end)})})}

/* ---- pads ---- */
var padKey='',padEls={},padCan=false,padMax=64,padCount=0;
var PAD_HUE=6;
function padHue(name){var n=0,t=String(name);for(var i=0;i<t.length;i++)n=(n*31+t.charCodeAt(i))>>>0;return n%PAD_HUE}
function padStatus(msg,bad){var e=$('pad-status');if(!msg){e.hidden=true;e.textContent='';return}e.hidden=false;e.textContent=msg;e.className='padstatus'+(bad?' bad':'')}
/* un son choisi par l'utilisateur → WAV mono 16 bits (la page sait lire MP3, OGG, M4A, FLAC…, le moteur ne lit que du WAV) */
function padEncodeWav(buf){
  var n=buf.length,ch=buf.numberOfChannels,sr=buf.sampleRate,out=new Int16Array(n),tmp=[],c,i;
  for(c=0;c<ch;c++)tmp.push(buf.getChannelData(c));
  for(i=0;i<n;i++){var v=0;for(c=0;c<ch;c++)v+=tmp[c][i];v/=ch;v=Math.max(-1,Math.min(1,v));out[i]=v<0?Math.round(v*32768):Math.round(v*32767)}
  var bytes=out.length*2,ab=new ArrayBuffer(44+bytes),dv=new DataView(ab);
  function str(o,t){for(var k=0;k<t.length;k++)dv.setUint8(o+k,t.charCodeAt(k))}
  str(0,'RIFF');dv.setUint32(4,36+bytes,true);str(8,'WAVE');str(12,'fmt ');dv.setUint32(16,16,true);dv.setUint16(20,1,true);dv.setUint16(22,1,true);dv.setUint32(24,sr,true);dv.setUint32(28,sr*2,true);dv.setUint16(32,2,true);dv.setUint16(34,16,true);str(36,'data');dv.setUint32(40,bytes,true);
  new Int16Array(ab,44).set(out);return ab}
function padDecode(file){
  return file.arrayBuffer().then(function(ab){
    var Ctx=window.AudioContext||window.webkitAudioContext;if(!Ctx)throw new Error('this browser cannot read audio files');
    var ctx;try{ctx=new Ctx({sampleRate:48000})}catch(e){ctx=new Ctx()}
    return ctx.decodeAudioData(ab).catch(function(){throw new Error('unknown format')}).then(function(b){try{ctx.close()}catch(e){}return b},function(e){try{ctx.close()}catch(x){}throw e})})}
var PAD_MAX_SEC=300;
function padAddFiles(files){
  var list=Array.prototype.slice.call(files||[]);if(!list.length)return;
  var done=0,okN=0,fails=[];
  function next(){
    if(!list.length){padStatus(okN?(okN===1?'1 sound added.':okN+' sounds added.')+(fails.length?' Rejected: '+fails.join(' · '):''):'No sound added. '+fails.join(' · '),!okN);refreshPads(true);return}
    var f=list.shift();done++;var label=f.name;
    if(padCount+okN>=padMax){fails.push(label+' (already '+padMax+' sounds: remove one)');list.length=0;return next()}
    padStatus('Adding “'+label+'”…'+(done>1||list.length?' ('+done+'/'+(done+list.length)+')':''),false);
    padDecode(f).then(function(b){
      if(b.duration>PAD_MAX_SEC)throw new Error('too long: '+Math.ceil(b.duration/60)+' min, 5 min max');
      if(b.duration<0.02)throw new Error('empty sound');
      var nm=f.name.replace(/\.[^.]+$/,'')||'Sound';
      return api('POST','/v1/pads/upload',{name:nm},new Blob([padEncodeWav(b)],{type:'application/octet-stream'}))}).then(function(){okN++},function(e){fails.push(label+' ('+(String(e.message||e)==='400'?'rejected':e.message||e)+')')}).then(next)}
  next()}
function padSetup(){
  var add=$('pad-add'),fi=$('pad-file');
  add.addEventListener('click',function(){fi.click()});
  fi.addEventListener('change',function(){var fl=fi.files;padAddFiles(fl);fi.value=''});
  var sec=$('sec-pads');
  ['dragenter','dragover'].forEach(function(t){sec.addEventListener(t,function(e){if(!padCan)return;e.preventDefault();sec.classList.add('drop')})});
  ['dragleave','drop'].forEach(function(t){sec.addEventListener(t,function(e){if(t==='dragleave'&&sec.contains(e.relatedTarget))return;sec.classList.remove('drop')})});
  sec.addEventListener('drop',function(e){if(!padCan)return;e.preventDefault();padAddFiles(e.dataTransfer&&e.dataTransfer.files)});
  $('pad-stop').addEventListener('click',function(){send('POST','/v1/pads/stop_all').then(function(){padsPlaying={};refreshPads(true)}).catch(function(){})})}
function dbTxt(v){var r=Math.round(v);return (r>0?'+':r<0?'−':'')+Math.abs(r)+' dB'}
function padBuild(grid,p){
  var hue=padHue(p.name);
  var nameEl=h('b',{text:p.name}),sp=h('span',{class:'dur'}),bar=h('i'),track=h('span',{class:'pbar','aria-hidden':'true'},[bar]);
  var ini=h('i',{class:'ini','aria-hidden':'true',text:(Array.from(String(p.name).trim())[0]||'?').toUpperCase()});
  var go=h('button',{class:'go',type:'button','aria-label':'Play '+p.name},[ini,h('div',{class:'nm'},[nameEl,sp])]);
  function sw(ic,txt,lab){var b=h('button',{class:'btn sw',type:'button','aria-pressed':'true','aria-label':lab});b.appendChild(icon(ic,16));b.appendChild(h('span',{text:txt}));return b}
  var hd=sw(GLYPH.headset,'Headphones','Headphones: '+p.name),st=sw(STREAM_ICON,'Voice chat','Voice chat: '+p.name),lv=null;
  var dest=h('div',{class:'dest'},[hd,st]);
  if(OBS_ON){lv=sw(GLYPH.monitor,'Stream','Stream: '+p.name);dest.appendChild(lv)}
  var vol=slider({min:-30,max:6,step:1,value:p.gain_db,label:'Volume of '+p.name,snap:1,snapTo:0,onInput:function(v){send('POST','/v1/pads/'+p.id+'/settings',{gain_db:v}).catch(function(){})},onLive:function(v){vt.textContent=dbTxt(v)}});
  var vt=h('span',{class:'vt',text:dbTxt(p.gain_db)});
  var loop=h('button',{class:'btn loopbtn',type:'button','aria-pressed':'false',text:'Loop','aria-label':'Loop: '+p.name});
  var volrow=h('div',{class:'padvol'},[h('span',{class:'vl',text:'Volume'}),vol,vt]);
  var ren=h('button',{class:'btn sm',type:'button',text:'Rename','aria-label':'Rename '+p.name}),del=h('button',{class:'btn sm danger',type:'button',text:'Remove','aria-label':'Remove '+p.name});
  var sub=h('span',{class:'pfsub'},[ren,del]),foot=h('div',{class:'padfoot'},[sub,loop]);
  var el=h('div',{class:'pad c'+hue,'data-pad':String(p.id)},[go,track,dest,volrow,foot]);
  go.addEventListener('click',function(){padsPlaying[p.id]=Date.now()+300;el.classList.add('playing');send('POST','/v1/pads/'+p.id+'/play',{mode:'restart'}).then(function(){refreshPads(true)}).catch(function(){el.classList.remove('playing');delete padsPlaying[p.id]})});
  function tog(b,k){b.addEventListener('click',function(){send('POST','/v1/pads/'+p.id+'/settings',(function(){var o={};o[k]='toggle';return o})()).then(function(){refreshPads(true)}).catch(function(){})})}
  tog(hd,'to_head');tog(st,'to_stream');if(lv)tog(lv,'to_obs');tog(loop,'loop');
  del.addEventListener('click',function(){
    sub.textContent='';foot.classList.add('editing');var q=h('span',{class:'ask',role:'alert',text:'Remove “'+p.name+'”? The sound file will be deleted.'});
    var yes=h('button',{class:'btn sm danger',type:'button',text:'Yes, remove'}),no=h('button',{class:'btn sm',type:'button',text:'No'});
    yes.addEventListener('click',function(){send('POST','/v1/pads/'+p.id+'/remove').then(function(){padStatus('“'+p.name+'” removed.',false);refreshPads(true)}).catch(function(){})});
    no.addEventListener('click',function(){sub.textContent='';foot.classList.remove('editing');sub.appendChild(ren);sub.appendChild(del);del.focus()});
    sub.appendChild(q);sub.appendChild(yes);sub.appendChild(no);no.focus()});
  ren.addEventListener('click',function(){
    sub.textContent='';foot.classList.add('editing');var inp=h('input',{type:'text',class:'renin',maxlength:'60','aria-label':'New sound name'});inp.value=p.name;
    var ok=h('button',{class:'btn sm',type:'button',text:'OK'}),no=h('button',{class:'btn sm',type:'button',text:'Cancel'});
    function cancel(){sub.textContent='';foot.classList.remove('editing');sub.appendChild(ren);sub.appendChild(del);ren.focus()}
    function go2(){var v=inp.value.trim();if(!v||v===p.name){cancel();return}send('POST','/v1/pads/'+p.id+'/rename',{name:v}).then(function(){refreshPads(true)}).catch(function(){})}
    ok.addEventListener('click',go2);no.addEventListener('click',cancel);
    inp.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();go2()}else if(e.key==='Escape'){e.preventDefault();cancel()}});
    sub.appendChild(inp);sub.appendChild(ok);sub.appendChild(no);inp.focus();inp.select()});
  grid.appendChild(el);
  padEls[p.id]={el:el,sp:sp,hd:hd,st:st,lv:lv,loop:loop,bar:bar,vol:vol,vt:vt}}
function renderPads(r){
  var list=r.pads||[],box=$('pads');
  padCan=!!r.can_add;padMax=r.max||64;padCount=list.length;
  $('pad-add').hidden=!padCan;$('pad-stop').hidden=!list.length;
  $('pad-hint').textContent=padCan?(list.length?'Click a pad to play it. Headphones, Voice chat and Stream choose where it goes. You can also drop audio files here.':'Drop audio files here or click “Add sounds” (WAV, MP3, OGG, M4A, FLAC; 5 minutes max per sound).'):'Click a pad to play it. Headphones, Voice chat and Stream choose where it goes.';
  var key=list.map(function(p){return p.id+':'+p.name}).join('|')+'#'+(OBS_ON?1:0)+(padCan?1:0);
  if(key!==padKey){padKey=key;box.textContent='';padEls={};
    if(!list.length){box.appendChild(h('div',{class:'empty padempty',text:padCan?'No sound yet. Add your first one with the pink button.':'No sound. Put .wav files in Soriq’s sounds folder (or pass --pads FOLDER to the engine).'}));return}
    var grid=h('div',{class:'pads'});box.appendChild(grid);
    list.forEach(function(p){padBuild(grid,p)})}
  list.forEach(function(p){var o=padEls[p.id];if(!o)return;
    var optimistic=padsPlaying[p.id]&&padsPlaying[p.id]>Date.now();
    o.el.classList.toggle('playing',!!(p.playing||optimistic));
    o.sp.textContent=p.seconds.toFixed(1)+' s'+(p.playing?' · playing':'');
    o.bar.style.width=(p.playing?Math.round((p.progress||0)*1000)/10:0)+'%';
    function pr(b,v){if(!b)return;b.setAttribute('aria-pressed',v?'true':'false');b.classList.toggle('on',!!v)}
    pr(o.hd,p.to_head);pr(o.st,p.to_stream);pr(o.lv,p.to_obs);pr(o.loop,p.loop);
    o.el.classList.toggle('routed',!!(p.to_head||p.to_stream||p.to_obs));
    o.vol.setValue(p.gain_db);if(!o.vol.busy())o.vt.textContent=dbTxt(p.gain_db)});
  for(var k in padsPlaying)if(padsPlaying[k]<=Date.now())delete padsPlaying[k];
  anyPlaying=list.some(function(p){return p.playing})}
var padsPlaying={},anyPlaying=false;

/* ---- santé audio : combien de temps prend chaque cycle, où ça coince ---- */
var HSTAGE=[['pull','reading sources'],['teq','track equalizer'],['noise','noise gate'],['voice','voice changer'],['chain','gate / equalizer / compressor'],['vst','VST3 plugins'],['ambience','echo + reverb'],['gain','gain'],['pads','pads'],['limiter','limiter'],['out','sending to the sound card']];
function hstageName(id){for(var i=0;i<HSTAGE.length;i++)if(HSTAGE[i][0]===id)return HSTAGE[i][1];return id}
function msTxt(v){return v.toFixed(2)+' ms'}
var hl=null;
function buildHealth(box){
  hl={};var card=h('div',{class:'card health',id:'audiohealth'});
  hl.verdict=h('p',{class:'verdict wait',role:'status'});
  hl.gauge=buildGauge();
  hl.head=h('p',{class:'hl'});hl.stream=h('p',{class:'hl'});
  var tb=h('tbody'),th=h('thead',{},[h('tr',{},[h('th',{scope:'col',text:'Step (longest, last 10 seconds)'}),h('th',{scope:'col',class:'n',text:'Headphones'}),h('th',{scope:'col',class:'n',text:'Voice chat'})])]);
  hl.rows={};HSTAGE.forEach(function(s){var a=h('td',{class:'n'}),b=h('td',{class:'n'}),r=h('tr',{},[h('th',{scope:'row',text:s[1]}),a,b]);tb.appendChild(r);hl.rows[s[0]]={tr:r,head:a,stream:b}});
  var det=h('details',{open:'open'},[h('summary',{text:'Detail by step'}),h('table',{class:'stages'},[th,tb])]);
  hl.dbody=h('tbody');hl.dkey='';
  var det2=h('details',{},[h('summary',{text:'Catch-ups by source (since launch)'}),h('p',{class:'hint',text:'Catch-up: late audio (≈ 27 ms) dropped all at once, heard as a click. Underrun: the player had nothing left to read.'}),h('table',{},[h('thead',{},[h('tr',{},[h('th',{scope:'col',text:'Source'}),h('th',{scope:'col',class:'n',text:'Headphones'}),h('th',{scope:'col',class:'n',text:'Voice chat'})])]),hl.dbody])]);
  var cp=h('button',{class:'btn pinkout',type:'button',text:'Copy report'}),rz=h('button',{class:'btn',type:'button',text:'Reset'});
  hl.area=h('textarea',{readonly:'readonly','aria-label':'Report to copy',hidden:'hidden'});
  cp.addEventListener('click',function(){var t=healthReport(hl.last);try{navigator.clipboard.writeText(t).then(function(){toast('Report copied: paste it in the conversation')},function(){showReport(t)})}catch(e){showReport(t)}});
  rz.addEventListener('click',function(){send('POST','/v1/audio_health/reset').then(function(){toast('Counters reset');refreshNow()}).catch(function(){})});
  var left=h('div',{class:'hleft'}),right=h('div',{class:'hright panel'},[hl.gauge.root]);
  left.appendChild(hl.verdict);left.appendChild(hl.head);left.appendChild(hl.stream);left.appendChild(det);left.appendChild(det2);left.appendChild(h('div',{class:'tools'},[cp,rz]));left.appendChild(hl.area);
  card.appendChild(left);card.appendChild(right);
  box.appendChild(card)}
function buildGauge(){
  var g={},svg=document.createElementNS(NSV,'svg');
  ['viewBox:0 0 200 118','width:100%','focusable:false','aria-hidden:true'].forEach(function(kv){var i=kv.indexOf(':');svg.setAttribute(kv.slice(0,i),kv.slice(i+1))});
  var tr=document.createElementNS(NSV,'path'),fl=document.createElementNS(NSV,'path');
  tr.setAttribute('d','M20 104A80 80 0 0 1 180 104');tr.setAttribute('class','gtrack');fl.setAttribute('d','M20 104A80 80 0 0 1 180 104');fl.setAttribute('class','gfill');fl.setAttribute('stroke-dasharray','0 400');
  svg.appendChild(tr);svg.appendChild(fl);g.fill=fl;
  g.val=h('b',{class:'gval',text:'—'});g.cap=h('span',{class:'gcap',text:'headphone buffer'});g.pill=h('span',{class:'gpill wait',text:'measuring'});g.sub=h('p',{class:'hint gsub'});
  g.root=h('div',{class:'gauge'},[h('h3',{class:'sub2',text:'My headphones'}),h('div',{class:'garc'},[svg,h('div',{class:'gtxt'},[g.val,g.cap])]),h('div',{class:'gpillrow'},[g.pill]),g.sub,h('p',{class:'hint',text:'Mic → headphones delay is not measured. Shown here: the engine’s margin on the headphone buffer.'})]);
  return g}
function setGauge(b,cyc){
  var g=hl.gauge,ratio=b.period_ms>0?b.compute_recent_ms/b.period_ms:0,r=Math.max(0,Math.min(1,ratio));
  g.val.textContent=b.period_ms.toFixed(1)+' ms';
  g.fill.setAttribute('stroke-dasharray',(251.3*r).toFixed(1)+' 400');
  var k=cyc<200?'wait':ratio<0.5?'ok':ratio<0.8?'warn':'bad',t=cyc<200?'measuring':ratio<0.5?'good':ratio<0.8?'medium':'high';
  g.pill.className='gpill '+k;g.pill.textContent=t;g.fill.setAttribute('class','gfill '+k);
  g.sub.textContent='Longest cycle: '+msTxt(b.compute_recent_ms)+' of '+msTxt(b.period_ms)+' of buffer'+(b.lead_recent_ms===null||b.lead_recent_ms===undefined?'':' · lowest margin '+msTxt(b.lead_recent_ms))+'.'}
function showReport(t){hl.area.hidden=false;hl.area.value=t;hl.area.focus();hl.area.select();toast('Select and copy the report (Ctrl+C)')}
function leadTxt(v){return v===null||v===undefined?'not measured':msTxt(v)}
function busLine(name,b,withLead){return name+' · buffer '+b.period_ms.toFixed(1)+' ms: longest cycle '+msTxt(b.compute_recent_ms)+' · late cycles '+b.over+(withLead?' · gaps '+b.underruns+' · lowest margin '+leadTxt(b.lead_recent_ms):'')+' · late wake-ups '+b.late}
function healthVerdict(a){
  var cyc=Math.min(a.head.cycles,a.stream.cycles||a.head.cycles);
  if(cyc<200)return['wait','Measuring…'];
  var over=a.head.over+a.stream.over,hole=a.head.underruns,late=a.head.late+a.stream.late;
  if(!over&&!hole&&!late)return['ok','All good: no cycle has run over its time since launch.'];
  if(!over&&!hole)return['warn',late+' late wake-up'+(late>1?'s':'')+' (Windows sometimes restarts the audio thread too late), but '+(a.head.lead_min_ms===null?'the headphone margin is not measured.':'no gap measured in the headphones: you may not even hear it.')+' If it still crackles, look at “Catch-ups by source”.'];
  var why=[];
  if(over){var w=a.head.over>=a.stream.over?a.head:a.stream,nm=a.head.over>=a.stream.over?'headphones':'voice chat';why.push(over+' cycle'+(over>1?'s':'')+' too long'+': processing took longer than the buffer (last time: '+nm+', '+msTxt(w.last_over.ms)+', slowest step: '+hstageName(w.last_over.stage)+').')}
  if(hole)why.push(hole+' gap'+(hole>1?'s':'')+' in the headphones: the sound card ran out of data (up to '+msTxt(a.head.worst_deficit_ms)+' short). Windows restarted the audio thread too late, this is not slow processing.');
  return['bad',why.join(' ')]}
function renderHealth(st){
  if(!hl)return;var a=st.audio_health;hl.last={a:a,load:st.load,drift:st.drift};
  var v=healthVerdict(a);if(hl.verdict.textContent!==v[1]){hl.verdict.textContent=v[1]}hl.verdict.className='verdict '+v[0];setGauge(a.head,Math.min(a.head.cycles,a.stream.cycles||a.head.cycles));
  hl.head.textContent=busLine('Headphones',a.head,true);hl.stream.textContent=busLine('Voice chat',a.stream,false);renderDrift(st.drift||[]);
  var worstH=a.head.worst,worstS=a.stream.worst;
  HSTAGE.forEach(function(s){var r=hl.rows[s[0]];r.head.textContent=msTxt(a.head.stages_ms[s[0]]);r.stream.textContent=msTxt(a.stream.stages_ms[s[0]]);r.head.className=s[0]===worstH&&a.head.compute_recent_ms>0.001?'n worst':'n';r.stream.className=s[0]===worstS&&a.stream.compute_recent_ms>0.001?'n worst':'n'})}
function driftCell(r){return r.catchups+' catch-up'+(r.catchups>1?'s':'')+' ('+Math.round(r.dropped_ms)+' ms dropped) · queue '+r.left_min_ms.toFixed(0)+' to '+r.left_max_ms.toFixed(0)+' ms'+(r.underruns?' · '+r.underruns+' underrun'+(r.underruns>1?'s':''):'')}
function renderDrift(list){
  var key=JSON.stringify(list);if(key===hl.dkey)return;hl.dkey=key;hl.dbody.textContent='';
  list.forEach(function(d){hl.dbody.appendChild(h('tr',{},[h('th',{scope:'row',text:d.name}),h('td',{class:'n',text:driftCell(d.readers.head)}),h('td',{class:'n',text:driftCell(d.readers.stream)})]))})}
function healthReport(x){
  if(!x)return'No measurement.';var a=x.a,L=['Soriq: audio report'];
  ['head','stream'].forEach(function(k){var b=a[k];L.push((k==='head'?'Headphones':'Voice chat')+': buffer '+b.period_ms.toFixed(2)+' ms; cycles '+b.cycles+' ; slow (over half the buffer) '+b.slow+'; late cycles '+b.over+'; gaps '+b.underruns+(b.lead_min_ms===null?'':' (max shortfall '+b.worst_deficit_ms.toFixed(2)+' ms; lowest margin '+b.lead_min_ms.toFixed(2)+' ms since launch, '+b.lead_recent_ms.toFixed(2)+' over 10 s)')+' ; late wake-ups '+b.late+' (1.5 to 2.5 periods '+b.late_hist[0]+' / 2.5 to 4: '+b.late_hist[1]+' / 4 to 8: '+b.late_hist[2]+' / more: '+b.late_hist[3]+'); max cycle '+b.compute_max_ms.toFixed(2)+' ms (recent '+b.compute_recent_ms.toFixed(2)+'); longest gap between cycles '+b.gap_max_ms.toFixed(2)+' ms (recent '+b.gap_recent_ms.toFixed(2)+')'+(b.last_over?' ; last dropout '+b.last_over.ms.toFixed(2)+' ms, step '+hstageName(b.last_over.stage):''))});
  L.push('Steps, longest over 10 s (ms), headphones / voice chat:');
  HSTAGE.forEach(function(s){L.push('  '+s[1]+': '+a.head.stages_ms[s[0]].toFixed(2)+' / '+a.stream.stages_ms[s[0]].toFixed(2))});
  L.push('Catch-ups by source (since launch):');
  (x.drift||[]).forEach(function(d){L.push('  '+d.name+': headphones '+driftCell(d.readers.head)+' ('+d.readers.head.ppm.toFixed(0)+' ppm) / voice chat '+driftCell(d.readers.stream)+' ('+d.readers.stream.ppm.toFixed(0)+' ppm)')});
  if(x.load)L.push('Load: headphones '+x.load.head_pct.toFixed(1)+' %, voice chat '+x.load.stream_pct.toFixed(1)+' %, total '+x.load.process_pct.toFixed(1)+' % of one core; latency caught up '+x.load.catchups+' times');
  return L.join('\n')}

/* ---- sorties : bloc fixe à droite ---- */
var outs=null;
function renderOut(st){
  if(!outs){var box=$('outs');box.textContent='';outs={};
    var cols=h('div',{class:'dockmeters'});
    outs.keys=OBS_ON?['head','stream','obs']:['head','stream'];
    outs.keys.forEach(function(k){var i=h('i'),v=h('span',{class:'db pill',text:'−∞ dBFS'}),t3=h('h3');t3.appendChild(icon(k==='head'?GLYPH.headset:STREAM_ICON,28));t3.appendChild(h('span',{text:k==='head'?'Headphones':k==='obs'?'Stream':'Voice chat'}));
      cols.appendChild(h('div',{class:'dockcol'},[t3,h('div',{class:'metwrap dockmw'},[h('div',{class:'vm','aria-hidden':'true','title':k==='head'?'What you hear':k==='obs'?'What goes to your streaming software':'What goes to your friends (Discord, calls)'},[i]),meterScale(DOCK_SCALE,-60,0,0,200)]),v]));outs[k]={i:i,v:v}});
    box.appendChild(cols);
    var cut=h('button',{class:'btn danger mutebtn cutall',type:'button','aria-pressed':'false','aria-label':'Mute all: headphones, voice chat and stream for every source'});cut.appendChild(icon(MUTE_ICON,20));cut.t=h('span',{text:'Mute all'});cut.appendChild(cut.t);
    cut.addEventListener('click',function(){
      var list=outs.sources||[];if(!list.length)return;
      var allCut=list.every(function(x){return x.head_mute&&x.stream_mute});
      var jobs=list.map(function(x){var q;
        if(!allCut){outs.saved[x.id]=[!!x.head_mute,!!x.stream_mute];q={head_mute:1,stream_mute:1}}
        else{var o=outs.saved[x.id]||[false,false];q={head_mute:o[0]?1:0,stream_mute:o[1]?1:0}}
        return send('POST','/v1/sources/'+x.id+'/sends',q).catch(function(){})});
      Promise.all(jobs).then(refreshNow)});
    box.appendChild(cut);outs.cut=cut;outs.saved={};
    var why=h('button',{class:'btn whybtn',type:'button',id:'why-btn',text:'Why can’t they hear me?'});why.addEventListener('click',openDiag);box.appendChild(why);
    var lim=h('button',{class:'btn limbtn',type:'button','aria-pressed':'true',text:'Limiter',title:'Protects your ears and your stream from peaks'});lim.addEventListener('click',function(){send('POST','/v1/master',{limiter_on:'toggle'}).then(refreshNow).catch(function(){})});
    var val=h('span',{class:'val'});var sl=slider({min:-12,max:0,step:.5,value:-1,label:'Limiter ceiling (dBFS)',onLive:function(v){val.textContent=fmt(v)},onInput:function(v){send('POST','/v1/master',{limiter_ceiling_db:v}).catch(function(){})}});
    box.appendChild(h('div',{class:'card'},[h('div',{class:'row'},[lim,sl,val])]));outs.lim=lim;outs.sl=sl;outs.val=val;
    outs.vol={};var vrows=[];
    [['head','out_head_db','Headphone volume','Headphones'],['stream','out_stream_db','Voice chat volume','Voice chat']].concat(OBS_ON?[['obs','out_obs_db','Stream volume','Stream']]:[]).forEach(function(k){
      var v=h('span',{class:'val',text:'0,0 dB'});
      var sl2=slider({min:-60,max:12,step:.5,value:0,label:k[2]+' (dB)',onLive:function(x){v.textContent=fmt(x)+' dB'},onInput:function(x){var q={};q[k[1]]=x;send('POST','/v1/master',q).catch(function(){})}});
      sl2.addEventListener('dblclick',function(){sl2.setValue(0);v.textContent='0,0 dB';var q={};q[k[1]]=0;send('POST','/v1/master',q).catch(function(){})});
      outs.vol[k[0]]={sl:sl2,v:v,key:k[1]};
      vrows.push(h('div',{class:'row volrow'},[h('span',{class:'vlab',text:k[3]}),sl2,v]))});
    box.appendChild(h('div',{class:'card volcard'},[h('h3',{class:'volh',text:'Master volume of the outputs'})].concat(vrows)));
    var prs=h('select',{class:'setsel profsel',id:'dock-prof','aria-label':'Load a profile'});
    prs.addEventListener('change',function(){if(prs.value)loadProfile(prs.value)});
    outs.prof={card:h('div',{class:'card volcard profcard'},[h('h3',{class:'volh',text:'Profile'}),prs]),sel:prs,key:null};
    outs.prof.card.hidden=true;box.appendChild(outs.prof.card);
    buildDuck(box);
    outs.hb={};
    function hbToggle(key,txt,aria){var b=h('button',{class:'btn hbtog',type:'button','aria-pressed':'false','aria-label':aria,text:txt});b.addEventListener('click',function(){var q={};q[key]='toggle';send('POST','/v1/master',q).then(refreshNow).catch(function(){})});return b}
    function hbSlider(key,lab,aria,min,max,step,unit,def){
      var v=h('span',{class:'val',text:''});
      var sl3=slider({min:min,max:max,step:step,value:def,label:aria,onLive:function(x){v.textContent=numTxt(x,unit)},onInput:function(x){var q={};q[key]=x;send('POST','/v1/master',q).catch(function(){})}});
      sl3.addEventListener('dblclick',function(){sl3.setValue(def);v.textContent=numTxt(def,unit);var q={};q[key]=def;send('POST','/v1/master',q).catch(function(){})});
      outs.hb[key]={sl:sl3,v:v,unit:unit};return h('div',{class:'hbrow'},[h('span',{class:'vlab',text:lab}),sl3,v])}
    var tb=hbToggle('head_bass_on','Bass boost','Bass boost in the headphones'),tl=hbToggle('head_level_on','Loudness leveling','Loudness leveling in the headphones');
    outs.hb.bassOn=tb;outs.hb.levelOn=tl;
    var hbd=h('details',{class:'card volcard hbcard'},[h('summary',{class:'volh',text:'Headphone boost',title:'Only in your headphones. Replaces the Windows enhancements, which Soriq bypasses.'}),
      tb,hbSlider('head_bass_db','Strength','Headphone bass strength (dB)',0,12,.5,'dB',6),hbSlider('head_bass_hz','Freq.','Headphone bass frequency (Hz)',40,250,5,'Hz',80),
      tl,hbSlider('head_level_pct','Strength','Loudness leveling strength (%)',0,100,5,'%',60)]);
    try{if(localStorage.getItem('soriq-open-hb')==='1')hbd.open=true}catch(e){}
    hbd.addEventListener('toggle',function(){try{localStorage.setItem('soriq-open-hb',hbd.open?'1':'0')}catch(e){}});
    box.appendChild(hbd);
    var hs=$('health-slot');outs.load=h('p',{class:'hint',id:'load'});hs.appendChild(outs.load);buildHealth(hs)}
  if(st.load){outs.load.textContent='Engine load (measured): headphones '+st.load.head_pct.toFixed(1)+' %, voice chat '+st.load.stream_pct.toFixed(1)+' %, total '+st.load.process_pct.toFixed(1)+' % of one core.'+(st.load.catchups>0?' Latency caught up '+st.load.catchups+' times since launch (after a hiccup, the engine drops the built-up delay instead of keeping it).':'')}
  if(st.audio_health)renderHealth(st);
  paintProfSel();paintDuck(st);
  outs.sources=st.sources;var allCut=st.sources.length>0&&st.sources.every(function(x){return x.head_mute&&x.stream_mute});outs.cut.setAttribute('aria-pressed',allCut?'true':'false');outs.cut.t.textContent=allCut?'Restore all':'Mute all';outs.cut.setAttribute('aria-label',allCut?'Restore all: headphones, voice chat and stream as before':'Mute all: headphones, voice chat and stream for every source');
  outs.keys.forEach(function(k){var d=toDb(st.written_peak[k]||0);setVMeter(outs[k].i,d);outs[k].v.textContent=dbTxt(d)});
  if(st.master){outs.lim.setAttribute('aria-pressed',st.master.limiter_on?'true':'false');outs.lim.classList.toggle('on',!!st.master.limiter_on);outs.sl.setValue(st.master.limiter_ceiling_db);outs.keys.forEach(function(k){var o=outs.vol[k],d=st.master[o.key];if(typeof d==='number'){o.sl.setValue(d);if(!o.sl.busy())o.v.textContent=fmt(d)+' dB'}});if(!outs.sl.busy())outs.val.textContent=fmt(st.master.limiter_ceiling_db);
    [['bassOn','head_bass_on'],['levelOn','head_level_on']].forEach(function(p){var b=outs.hb[p[0]],on=!!st.master[p[1]];b.setAttribute('aria-pressed',on?'true':'false');b.classList.toggle('on',on)});
    ['head_bass_db','head_bass_hz','head_level_pct'].forEach(function(k){var o=outs.hb[k],d=st.master[k];if(o&&typeof d==='number'){o.sl.setValue(d);if(!o.sl.busy())o.v.textContent=numTxt(d,o.unit)}})}}

/* ---- ducking : la musique baisse quand tu parles ---- */
function buildDuck(box){
  function toggle(key,text,aria){var b=h('button',{class:'btn hbtog',type:'button','aria-pressed':'false','aria-label':aria,text:text});b.addEventListener('click',function(){var q={};q[key]='toggle';send('POST','/v1/master',q).then(refreshNow).catch(function(){})});return b}
  var dk={sl:{},tracks:{},key:null};
  function row(key,lab,aria,min,max,step,def,show){
    var v=h('span',{class:'val'});
    var sl=slider({min:min,max:max,step:step,value:def,label:aria,onLive:function(x){v.textContent=show(x)},onInput:function(x){var q={};q[key]=x;send('POST','/v1/master',q).catch(function(){})}});
    sl.addEventListener('dblclick',function(){sl.setValue(def);v.textContent=show(def);var q={};q[key]=def;send('POST','/v1/master',q).catch(function(){})});
    dk.sl[key]={sl:sl,v:v,show:show};return h('div',{class:'hbrow duckrow'},[h('span',{class:'vlab',text:lab}),sl,v])}
  dk.on=toggle('duck_on','Lower the music when I talk','Lower the music when I talk');
  dk.head=toggle('duck_head','In my headphones too','Also lower the music in my headphones');
  dk.live=h('span',{class:'ducklive',text:'active'});dk.live.hidden=true;
  dk.state=h('span',{class:'duckstate',text:''});
  dk.list=h('div',{class:'ducklist',role:'group','aria-label':'Tracks that drop when you talk'});
  var card=h('details',{class:'card volcard hbcard duckcard',id:'duck-card'},[h('summary',{class:'volh',title:'Music drops by itself when you talk, then comes back.'},[h('span',{text:'Ducking'}),dk.state,dk.live]),
    dk.on,
    h('p',{class:'hint',text:'Tracks that drop:'}),dk.list,
    row('duck_db','Drop','How much it drops (dB)',3,30,1,12,function(x){return '−'+Math.round(x)+' dB'}),
    row('duck_threshold_db','Threshold','Voice level that triggers it (dB)',-60,-10,1,-35,function(x){return String(Math.round(x)).replace('-','−')+' dB'}),
    row('duck_release_ms','Recovery','Time to come back up after you speak (seconds)',100,3000,100,600,function(x){return (x/1000).toFixed(1)+' s'}),
    dk.head,
    h('p',{class:'hint',text:'If the music doesn’t drop, lower the threshold. If noise triggers it, raise it.'})]);
  try{if(localStorage.getItem('soriq-open-duck')==='1')card.open=true}catch(e){}
  card.addEventListener('toggle',function(){try{localStorage.setItem('soriq-open-duck',card.open?'1':'0')}catch(e){}});
  outs.duck=dk;box.appendChild(card)}
function paintDuck(st){
  var dk=outs&&outs.duck,m=st.master;if(!dk||!m)return;
  [['on','duck_on'],['head','duck_head']].forEach(function(p){var b=dk[p[0]],on=!!m[p[1]];b.setAttribute('aria-pressed',on?'true':'false');b.classList.toggle('on',on)});
  dk.state.textContent=m.duck_on?'on':'off';dk.live.hidden=!(m.duck_on&&typeof m.duck_gain==='number'&&m.duck_gain<.9);
  Object.keys(dk.sl).forEach(function(k){var o=dk.sl[k],v=m[k];if(typeof v==='number'){o.sl.setValue(v);if(!o.sl.busy())o.v.textContent=o.show(v)}});
  var tr=(st.sources||[]).filter(function(x){return x.kind==='app'||x.kind==='device'||x.kind==='test'});
  var key=tr.map(function(x){return x.id+':'+x.name}).join('|');
  if(key!==dk.key){dk.key=key;dk.list.textContent='';dk.tracks={};
    tr.forEach(function(x){var b=h('button',{class:'btn chip routebtn duckchip',type:'button','aria-pressed':'false','aria-label':'Lower when I talk: '+x.name,text:x.name});
      b.addEventListener('click',function(){send('POST','/v1/sources/'+x.id+'/sends',{duck:'toggle'}).then(refreshNow).catch(function(){})});dk.tracks[x.id]=b;dk.list.appendChild(b)});
    if(!tr.length)dk.list.appendChild(h('p',{class:'hint',text:'Add your music in the Mixer first.'}))}
  tr.forEach(function(x){var b=dk.tracks[x.id];if(!b)return;b.setAttribute('aria-pressed',x.duck?'true':'false');b.classList.toggle('on',!!x.duck)})}

/* ---- profils : des réglages à charger selon le live ---- */
var prof={list:[],active:'',max:16,ver:0},profBusy=false,profDel='';
function setProfiles(r){
  var key=JSON.stringify([r.profiles,r.active]),old=JSON.stringify([prof.list,prof.active]);
  prof.list=r.profiles||[];prof.active=r.active||'';prof.max=r.max||16;
  if(key!==old){prof.ver++;setKey=''}}
function loadProfiles(){if(profBusy||restarting)return;profBusy=true;api('GET','/v1/profiles').then(setProfiles).catch(function(){}).then(function(){profBusy=false})}
function profCall(path,name,body,done){
  return api('POST','/v1/profiles/'+path,{name:name},body).then(function(r){setProfiles(r);if(done)toast(done,true);refreshNow()}).catch(function(e){toast('Rejected: '+e.message);throw e})}
function loadProfile(name){profCall('load',name,null,'Profile “'+name+'” loaded').catch(function(){})}
function paintProfSel(){
  var p=outs&&outs.prof;if(!p)return;
  var key=JSON.stringify([prof.list,prof.active]);if(key===p.key)return;p.key=key;
  p.card.hidden=!prof.list.length;p.sel.textContent='';
  if(!prof.active)p.sel.appendChild(h('option',{value:'',text:'Pick a profile'}));
  prof.list.forEach(function(n){var o=h('option',{value:n,text:n});if(n===prof.active)o.selected=true;p.sel.appendChild(o)})}
function saveFile(name,text){
  var a=h('a',{href:URL.createObjectURL(new Blob([text],{type:'text/plain;charset=utf-8'})),download:'Soriq - '+name.replace(/[\\/:*?"<>|]+/g,'-')+'.soriq'});
  document.body.appendChild(a);a.click();setTimeout(function(){URL.revokeObjectURL(a.href);a.remove()},1000)}
function exportProfile(name){api('GET','/v1/profiles/export',{name:name}).then(function(r){saveFile(name||'my settings',r.file);toast('File saved to your downloads',true)}).catch(function(e){toast('Rejected: '+e.message)})}
function importProfile(file){
  if(!file)return;
  if(file.size>262144){toast('File too large for a Soriq profile');return}
  var base=file.name.replace(/\.(soriq|txt)$/i,'').replace(/\.soriq$/i,'').replace(/^Soriq - /i,'').replace(/ \(\d+\)$/,'').trim().slice(0,28)||'Imported';
  file.text().then(function(text){
    var name=base,i=2,have=prof.list.map(function(n){return n.toLowerCase()});while(have.indexOf(name.toLowerCase())>=0)name=base+' '+(i++);
    profCall('import',name,text,'Profile “'+name+'” added. Click “Load” to apply it.').catch(function(){})})}
function profPanel(panel,st){
  var p=h('div',{class:'panel setp',id:'prof-panel'},[sethead(ICO_LAYERS,'Profiles','pink'),h('p',{class:'hint',text:'A profile keeps your volumes, outputs, effects, equalizers, soundboard and ducking. Make one per kind of stream.'})]);
  prof.list.forEach(function(n,i){
    var btns;
    if(profDel===n){
      var yes=h('button',{class:'btn danger',type:'button',id:'prof-yes-'+i,text:'Yes, delete'}),no=h('button',{class:'btn',type:'button',id:'prof-no-'+i,text:'Cancel'});
      yes.addEventListener('click',function(){profDel='';profCall('delete',n,null,'Profile deleted').catch(function(){})});
      no.addEventListener('click',function(){profDel='';setKey='';renderSettings(st)});btns=[yes,no]}
    else{
      var load=h('button',{class:'btn primary profload',type:'button',id:'prof-load-'+i,'aria-label':'Load profile '+n,text:'Load'});load.addEventListener('click',function(){loadProfile(n)});
      var up=h('button',{class:'btn',type:'button',id:'prof-up-'+i,'aria-label':'Update profile '+n+' with your current settings',title:'Replaces this profile with your current settings',text:'Update'});up.addEventListener('click',function(){profCall('save',n,null,'Profile “'+n+'” updated').catch(function(){})});
      var ex=h('button',{class:'btn',type:'button',id:'prof-ex-'+i,'aria-label':'Export profile '+n,text:'Export'});ex.addEventListener('click',function(){exportProfile(n)});
      var del=h('button',{class:'btn hkdel',type:'button',id:'prof-del-'+i,'aria-label':'Delete profile '+n,title:'Delete',text:'✕'});del.addEventListener('click',function(){profDel=n;setKey='';renderSettings(st);$('prof-no-'+i).focus()});
      btns=[load,up,ex,del]}
    p.appendChild(h('div',{class:'profrow'},[h('div',{class:'profname'},[h('b',{text:n}),n===prof.active?h('small',{text:'Last loaded'}):null]),h('div',{class:'btnrow'},btns)]))});
  var name=h('input',{type:'text',class:'setsel',id:'prof-name',maxlength:'30',placeholder:'Profile name (Game, Just chatting…)','aria-label':'New profile name',autocomplete:'off'});name.value=profDraft;
  name.addEventListener('input',function(){profDraft=name.value});
  var add=h('button',{class:'btn primary',type:'button',id:'prof-add',text:'Save my settings'});
  function doAdd(){var n=name.value.trim();if(!n){toast('Give the profile a name');name.focus();return}
    if(prof.list.some(function(x){return x.toLowerCase()===n.toLowerCase()})){toast('That name exists: use “Update” on its row');return}
    profCall('save',n,null,'Profile “'+n+'” saved').then(function(){profDraft='';setKey=''}).catch(function(){})}
  add.addEventListener('click',doAdd);name.addEventListener('keydown',function(e){if(e.key==='Enter'){e.preventDefault();doAdd()}});
  p.appendChild(h('div',{class:'profnew'},[name,add]));
  panel.appendChild(p);
  var file=h('input',{type:'file',id:'prof-file',accept:'.soriq,.txt',class:'sr-file','aria-hidden':'true',tabindex:'-1'});file.addEventListener('change',function(){importProfile(file.files[0]);file.value=''});
  var imp=h('button',{class:'btn',type:'button',id:'prof-import',text:'Import a file'});imp.addEventListener('click',function(){file.click()});
  var all=h('button',{class:'btn',type:'button',id:'prof-export-now',text:'Export my current settings'});all.addEventListener('click',function(){exportProfile('')});
  panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_LAYERS,'Share','cyan'),h('p',{class:'hint',text:'Send the file to a friend, or keep it as a backup. Loading a profile never unmutes a mic you muted. VST3 plugins are not part of profiles.'}),h('div',{class:'btnrow'},[imp,all,file])]))}
var profDraft='';

/* ---- « Pourquoi on ne m’entend pas ? » : écoute 4 secondes, puis cherche la panne ---- */
var diag=null;
function closeDiag(){if(!diag)return;var d=diag;diag=null;clearInterval(d.timer);document.removeEventListener('keydown',d.keys,true);d.root.remove();if(d.back&&d.back.focus&&document.contains(d.back))d.back.focus()}
function openDiag(){
  if(diag||news||wiz||tour)return;
  var body=h('div',{class:'newslist diagbody',tabindex:'0','aria-live':'polite'}),foot=h('div',{class:'newsfoot'});
  var panel=h('div',{class:'newspanel diagpanel',role:'dialog','aria-modal':'true','aria-labelledby':'diag-title'},[h('div',{class:'newshead'},[h('p',{class:'kicker',text:'Diagnosis'}),h('h2',{id:'diag-title',text:'Why can’t they hear me?'})]),body,foot]);
  var root=h('div',{class:'newswrap'},[panel]);
  diag={root:root,body:body,foot:foot,back:document.activeElement,keys:trapKeys(panel,closeDiag),timer:0};
  document.body.appendChild(root);document.addEventListener('keydown',diag.keys,true);listen()}
function diagFoot(again){
  var f=diag.foot;f.textContent='';
  if(again){var r=h('button',{class:'btn',type:'button',id:'diag-again',text:'Run the test again'});r.addEventListener('click',listen);f.appendChild(r)}
  var c=h('button',{class:'btn news-main',type:'button',id:'diag-close',text:'Close'});c.addEventListener('click',closeDiag);f.appendChild(c);c.focus()}
function listen(){
  var d=diag;if(!d)return;clearInterval(d.timer);
  var bar=h('i'),left=h('b',{class:'diagcount',text:'4'});
  d.body.textContent='';d.body.appendChild(h('p',{class:'diagsay',text:'Talk normally, as if you were live.'}));d.body.appendChild(h('div',{class:'meter diagmeter','aria-hidden':'true'},[bar]));d.body.appendChild(h('p',{class:'hint'},[h('span',{text:'Listening for '}),left,h('span',{text:' s'})]));
  diagFoot(false);
  var seen={input:-120,out:-120,st:null},t0=Date.now(),busy=false;
  d.timer=setInterval(function(){
    var el=Date.now()-t0;left.textContent=String(Math.max(1,Math.ceil((4000-el)/1000)));
    if(el>=4000){clearInterval(d.timer);if(!seen.st){d.body.textContent='';d.body.appendChild(diagItem({bad:true,t:'The engine is not responding',x:'Restart Soriq, then run the test again.'}));diagFoot(true)}else showDiag(seen);return}
    if(busy)return;busy=true;
    api('GET','/v1/state').then(function(st){
      seen.st=st;var mic=(st.sources||[]).filter(function(x){return x.id===0})[0];
      if(mic){var lv=srcDb(mic);seen.input=Math.max(seen.input,lv);setMeterDb(bar,lv)}
      if(st.master&&st.master.mic_out>0)seen.out=Math.max(seen.out,toDb(st.master.mic_out))}).catch(function(){}).then(function(){busy=false})},150)}
/* la liste des pannes trouvées, la plus probable d’abord ; « fix » répare en un clic */
function diagnose(seen){
  var st=seen.st,m=st.master||{},r=st.routing||{},lost=st.lost||[],out=[];
  var mic=(st.sources||[]).filter(function(x){return x.id===0})[0];
  function isLost(role){return lost.some(function(l){return l.role===role})}
  function sends(q){return function(){return send('POST','/v1/sources/0/sends',q)}}
  function master(q){return function(){return send('POST','/v1/master',q)}}
  function goAudio(){return function(){closeDiag();setTab='audio';setKey='';showPage('reglages',true);return Promise.resolve()}}
  if(!mic||isLost('mic'))return[{bad:true,t:'Your mic is unplugged',x:'Plug it back in: Soriq picks it up by itself. You can also choose another one.',fix:goAudio(),b:'Choose a mic'}];
  if(mic.stream_mute)out.push({bad:true,t:'Your mic is muted',x:'Others can’t hear you while your mic’s voice chat mute is on.',fix:sends({stream_mute:0}),b:'Unmute my mic'});
  if(seen.input<-60){out.push({bad:true,t:'Soriq gets no sound from your mic',x:'Check the mute button on your mic or sound card, its gain, phantom power for an XLR mic, and in Windows: Settings › Privacy › Microphone. Also check the right mic is selected.',fix:goAudio(),b:'Choose the mic'});return out}
  if(!mic.stream_mute&&mic.stream_db<=-40)out.push({bad:true,t:'Your mic volume is almost at zero',x:'Your mic’s voice chat fader is at '+fmt(mic.stream_db)+' dB.',fix:sends({stream_db:0}),b:'Reset to 0 dB'});
  if(OBS_ON&&mic.to_stream===false)out.push({bad:true,t:'Your voice is not sent to voice chat',x:'“Voice chat” is unchecked on your mic’s “Sends to” row.',fix:sends({to_stream:1}),b:'Send to voice chat'});
  if(OBS_ON&&mic.to_obs===false)out.push({bad:true,t:'Your voice is not sent to the stream',x:'“Stream” is unchecked on your mic’s “Sends to” row.',fix:sends({to_obs:1}),b:'Send to stream'});
  if(typeof m.out_stream_db==='number'&&m.out_stream_db<=-40)out.push({bad:true,t:'The voice chat master volume is almost at zero',x:'It is at '+fmt(m.out_stream_db)+' dB, in the Outputs panel.',fix:master({out_stream_db:0}),b:'Reset to 0 dB'});
  if(OBS_ON&&typeof m.out_obs_db==='number'&&m.out_obs_db<=-40)out.push({bad:true,t:'The stream master volume is almost at zero',x:'It is at '+fmt(m.out_obs_db)+' dB, in the Outputs panel.',fix:master({out_obs_db:0}),b:'Reset to 0 dB'});
  if(isLost('stream'))out.push({bad:true,t:'The voice chat output is missing',x:'The voice chat virtual cable is gone. Plug it back or choose another.',fix:goAudio(),b:'Open settings'});
  else if(r.stream&&!r.obs_device)out.push({bad:true,t:'The voice chat output is not a virtual cable',x:'It is set to “'+r.stream+'”: your friends and your streaming software can’t hear you through it.',fix:goAudio(),b:'Choose a cable'});
  if(isLost('obs'))out.push({bad:true,t:'The stream output is missing',x:'The 2nd virtual cable is gone. Plug it back or choose another.',fix:goAudio(),b:'Open settings'});
  if(seen.out<-60&&!isLost('stream')){
    var f=mic.fx||{};
    if(f.gate_on&&typeof f.gate_threshold_db==='number'&&seen.input<f.gate_threshold_db+3)out.push({bad:true,t:'The noise gate is cutting your voice',x:'Its threshold ('+fmt(f.gate_threshold_db)+' dB) is higher than your voice ('+fmt(seen.input)+' dB). Lower it on the Voice page, or turn the gate off.',fix:function(){return send('POST','/v1/sources/0/fx',{gate_on:0})},b:'Turn the gate off'});
    else out.push({bad:true,t:'Your voice comes in, but nothing comes out after the effects',x:'Turn off the Voice page effects and your VST3 plugins one by one to find the culprit.',fix:function(){closeDiag();showPage('voix',true);return Promise.resolve()},b:'Open the Voice page'})}
  if(seen.input<-40)out.push({bad:false,t:'Your mic signal is very weak',x:'Raise the gain on the mic, your sound card or in Windows sound settings.'});
  return out}
function diagItem(it){
  var box=h('div',{class:'diagitem'+(it.bad?' bad':it.ok?' ok':' warn')},[h('b',{text:it.t}),h('span',{class:'txt',text:it.x})]);
  if(it.fix){var b=h('button',{class:'btn diagfix',type:'button',text:it.b});b.addEventListener('click',function(){b.disabled=true;it.fix().then(function(){if(!diag)return;b.textContent='Done';refreshNow()}).catch(function(){b.disabled=false})});box.appendChild(b)}
  return box}
function showDiag(seen){
  var d=diag;if(!d)return;var list=diagnose(seen),r=seen.st.routing||{};
  d.body.textContent='';
  if(!list.some(function(x){return x.bad})){
    var where=r.obs?'In Discord, pick “'+(r.obs_device||r.stream)+'” as your mic. In your streaming software, “'+(r.obs_other_end||r.obs)+'”.':'In Discord and your streaming software, pick “'+(r.obs_device||r.stream)+'” as your mic.';
    d.body.appendChild(diagItem({ok:true,t:'On Soriq’s side, your voice gets through',x:where+' Also check you are not muted over there.'}))}
  list.forEach(function(it){d.body.appendChild(diagItem(it))});
  diagFoot(true)}

/* ---- Vue Avancée : tranches, routage, rack d'effets ---- */
var RACK=[
 ['nr_on','Clear voice (AI)','voice chat and stream only · +20 ms',[['nr_amount_pct','Strength',0,100,5,'%']]],
 ['voice_on','Voice changer','voice chat and stream · +50 ms',[['voice_pitch_st','Pitch',-12,12,.5,'semitones'],['voice_formant_st','Tone',-6,6,.5,'semitones']],'voice'],
 ['gate_on','Noise gate','cuts noise between words',[['gate_threshold_db','Threshold',-90,0,1,'dBFS'],['gate_attack_ms','Attack',.1,100,.1,'ms'],['gate_release_ms','Release',5,2000,5,'ms'],['gate_range_db','Reduction',-90,0,1,'dB']],'calib'],
 ['eq_on','Equalizer','3 bands',[['eq_low_db','Lows',-18,18,.5,'dB'],['eq_mid_db','Mids',-18,18,.5,'dB'],['eq_mid_hz','Mid frequency',200,8000,10,'Hz'],['eq_high_db','Highs',-18,18,.5,'dB']]],
 ['comp_on','Compressor','a more even voice',[['comp_threshold_db','Threshold',-60,0,1,'dBFS'],['comp_ratio','Strength',1,20,.5,':1'],['comp_attack_ms','Attack',.1,200,.1,'ms'],['comp_release_ms','Release',5,2000,5,'ms'],['comp_makeup_db','Makeup gain',0,24,.5,'dB']]],
 ['echo_on','Echo','repeats',[['echo_time_ms','Time between repeats',20,1000,10,'ms'],['echo_feedback_pct','Repeats',0,90,5,'%'],['echo_mix_pct','Amount',0,100,5,'%'],['echo_damp_pct','Softer highs',0,100,5,'%']],'echo'],
 ['reverb_on','Reverb','room echo',[['reverb_mix_pct','Amount',0,100,5,'%'],['reverb_size_pct','Room size',0,100,5,'%'],['reverb_damp_pct','Softer highs',0,100,5,'%'],['reverb_predelay_ms','Delay before the echo',0,200,5,'ms']],'room']
];
function numTxt(v,u){return String(Math.round(v*100)/100).replace('-','−')+' '+u}
function setVMeter(el,d,top){el.style.height=Math.max(0,Math.min(100,(d+60)/(60+(top||0))*100)).toFixed(1)+'%';el.className=d>-3?'clip':d>-12?'warn':''}
function vfader(o){ /* {id,key,aria,label} */
  var val=h('span',{class:'db',text:'0,0 dB'});
  function push(d){var q={};q[o.key]=d;send('POST','/v1/sources/'+o.id+'/sends',q).catch(function(){})}
  var sl=dbslider({label:o.aria,onLive:function(d){val.textContent=fmt(d)+' dB'},onInput:push});
  sl.setAttribute('aria-orientation','vertical');
  sl.addEventListener('dblclick',function(){sl.zero();val.textContent='0,0 dB';push(0)});
  var col=h('div',{class:'fcol'},[h('span',{class:'lab',text:o.label}),faderBox(sl),val]);
  return {col:col,sl:sl,val:val}}
var advKey='',advs=[],advEqId=null;
/* mini courbe d'égaliseur d'une tranche : 5 bandes de la piste (mêmes formules que le moteur), ou les 3 bandes du micro */
function miniEq(){
  var svg=document.createElementNS(NSV,'svg');svg.setAttribute('viewBox','0 0 200 70');svg.setAttribute('aria-hidden','true');svg.setAttribute('focusable','false');svg.setAttribute('class','eqmini');
  var g=document.createElementNS(NSV,'path');g.setAttribute('class','eqgrid');g.setAttribute('d','M0 35H200M50 0V70M100 0V70M150 0V70');svg.appendChild(g);
  var c=document.createElementNS(NSV,'path');c.setAttribute('class','eqline');svg.appendChild(c);
  var dots=[0,1,2,3,4].map(function(){var d=document.createElementNS(NSV,'circle');d.setAttribute('r','3.6');d.setAttribute('class','eqdot');svg.appendChild(d);return d});
  function X(f){return 200*Math.log(f/20)/Math.log(1000)}function Y(d){return 35-Math.max(-15,Math.min(15,d))/15*30}
  return {svg:svg,setTeq:function(t){var db=[],hz=[];for(var i=0;i<5;i++){db.push(t['teq_b'+(i+1)+'_db']||0);hz.push(t['teq_b'+(i+1)+'_hz']||TEQ_BANDS[i][3])}
      var d='';for(var k=0;k<=60;k++){var f=20*Math.pow(1000,k/60);d+=(k?'L':'M')+X(f).toFixed(1)+' '+Y(teqResp(db,hz,f)).toFixed(1)}
      c.setAttribute('d',d);dots.forEach(function(e,i){e.setAttribute('cx',X(hz[i]).toFixed(1));e.setAttribute('cy',Y(db[i]).toFixed(1));e.style.display=''});svg.setAttribute('class','eqmini'+(t.teq_on?'':' off'))},
    setFx:function(f){var xs=[X(100),X(1000),X(8000)],ys=[f.eq_low_db||0,f.eq_mid_db||0,f.eq_high_db||0].map(Y);
      c.setAttribute('d','M0 '+ys[0].toFixed(1)+'C'+(xs[0]+20)+' '+ys[0].toFixed(1)+' '+(xs[1]-30)+' '+ys[1].toFixed(1)+' '+xs[1].toFixed(1)+' '+ys[1].toFixed(1)+'S'+(xs[2]-20)+' '+ys[2].toFixed(1)+' '+xs[2].toFixed(1)+' '+ys[2].toFixed(1)+'L200 '+ys[2].toFixed(1));
      dots.forEach(function(e,i){if(i<3){e.setAttribute('cx',xs[i].toFixed(1));e.setAttribute('cy',ys[i].toFixed(1))}else e.style.display='none'});svg.setAttribute('class','eqmini'+(f.eq_on?'':' off'))}}}
var OBS_ON=false,VOD_ON=false;
/* « Part vers » : où va cette source, vocal et/ou live. Seulement quand une 2e sortie (live) est configurée. */
function routeRow(s,suffix){
  var row=h('div',{class:'routerow',role:'group','aria-label':'Destinations for '+s.name+suffix},[h('span',{class:'lab',text:'Sends to'})]);row.b={};
  [['to_stream','Voice chat','voice chat (Discord, calls, game…)','Send to voice chat'],['to_obs','Stream','the stream (your streaming software)','Send to stream'],['to_vod','VOD','the VOD (your replay)','Keep in the VOD']].forEach(function(p){
    var b=h('button',{class:'btn chip routebtn',type:'button','aria-pressed':'true','aria-label':p[3]+': '+s.name+suffix,title:'Sends this source to '+p[2]+' or not.'+(p[0]==='to_stream'?' Headphones are not affected.':''),text:p[1]});
    b.addEventListener('click',function(){var q={};q[p[0]]='toggle';send('POST','/v1/sources/'+s.id+'/sends',q).then(refreshNow).catch(function(){})});
    row.b[p[0]]=b;row.appendChild(b)});
  row.hidden=true;return row}
function paintRoute(row,s){if(!row)return;row.hidden=!(OBS_ON||VOD_ON);row.b.to_obs.hidden=!OBS_ON;row.b.to_vod.hidden=!VOD_ON;row.classList.toggle('three',OBS_ON&&VOD_ON);['to_stream','to_obs','to_vod'].forEach(function(k){var on=s[k]!==false,b=row.b[k];b.setAttribute('aria-pressed',on?'true':'false');b.classList.toggle('on',on)})}
function buildAdv(s){
  var a={id:s.id,fx:!!s.fx,samples:null,running:false};
  var meter=h('i'),lvl=h('span',{class:'db',text:'−∞'});a.meter=meter;a.lvl=lvl;
  var fh=vfader({id:s.id,key:'head_db',aria:'Headphones: '+s.name+' (advanced view)',label:'Headphones'}),fs=vfader({id:s.id,key:'stream_db',aria:'Voice chat: '+s.name+' (advanced view)',label:'Voice chat'});
  a.fh=fh;a.fs=fs;
  function mute(key,label){var b=h('button',{class:'btn danger mutebtn',type:'button','aria-pressed':'false','aria-label':'Mute '+label+' — '+s.name+' (advanced view)'});b.appendChild(icon(MUTE_ICON,18));b.t=h('span',{text:'Mute '+label});b.appendChild(b.t);
    b.addEventListener('click',function(){var q={};q[key]='toggle';send('POST','/v1/sources/'+s.id+'/sends',q).then(refreshNow).catch(function(){})});return b}
  a.mh=mute('head_mute','headphones');a.ms=mute('stream_mute','voice chat');
  var who=whoOf(s);
  var parts=[h('div',{class:'cardhead'},[who,kebab(s,' (advanced view)',who)])];
  if(s.kind==='app'){a.other=otherNote(s);parts.push(a.other.el)}
  /* égaliseur : courbe de la piste (applications, périphériques) ou des 3 bandes du micro */
  if(s.teq||s.fx){a.mini=miniEq();
    var eb=h('button',{class:'eqbtn',type:'button','aria-label':s.teq?'Open the equalizer: '+s.name+' (advanced view)':'Mic equalizer: open the Voice page'},[h('span',{class:'eqlab',text:'Equalizer'}),a.mini.svg]);
    eb.addEventListener('click',function(){if(s.teq)toggleAdvEq(a);else showPage('voix',true)});a.eqbtn=eb;parts.push(eb)}
  parts.push(h('div',{class:'faders'},[h('div',{class:'fcol metcol'},[h('span',{class:'lab',text:'Input'}),h('div',{class:'metwrap mw2'},[h('div',{class:'vm vm2','aria-hidden':'true'},[meter]),faderScale()]),lvl]),fh.col,fs.col]),h('div',{class:'mutes'},[a.mh,a.ms]),(a.route=routeRow(s,' (advanced view)')));
  a.strip=h('div',{class:'strip chan2','data-adv-source':String(s.id)},parts);
  if(s.teq)a.teq=buildTeq(s,true);
  /* chaîne d'effets (micro) : une case par effet, dans l'ordre du signal */
  if(s.fx){
    a.tog={};var flow=h('ol',{class:'fxflow','aria-label':'Effect order: '+s.name});
    flow.appendChild(h('li',{class:'fxnode end'},[h('span',{text:'Mic'})]));
    VMODS.forEach(function(m){
      if(m.vst||!m.on)return;
      var b=h('button',{class:'fxchip',type:'button','aria-pressed':'false','aria-label':'On: '+m.t+', '+s.name+' (advanced view)'},[h('span',{class:'fxico'},[icon(m.ic,22)]),h('b',{text:m.t})]);
      b.addEventListener('click',function(){var q={};q[m.on]='toggle';send('POST','/v1/sources/'+s.id+'/fx',q).then(refreshNow).catch(function(){})});a.tog[m.on]=b;
      flow.appendChild(h('li',{class:'fxnode '+(m.tone||'')},[h('div',{class:'fxcell'},[b,h('small',{class:'fxsub',text:m.sub})])]))});
    flow.appendChild(h('li',{class:'fxnode end'},[h('span',{text:'Voice chat and stream'})]));
    var go=h('button',{class:'btn pinkout',type:'button',text:'Adjust effects (Voice page)'});go.addEventListener('click',function(){showPage('voix',true)});
    var mon=h('div',{class:'fxmon'},[h('p',{class:'fxh',text:'In your headphones'}),
      monitorSwitch(s,'fx_voice_monitor_on','Hear my voice','In your headphones too, instead of your direct voice: your headphones lag by 50 ms while this is on.',a.tog),
      monitorSwitch(s,'fx_monitor_on','Hear echo and reverb','In your headphones too (your direct voice stays instant).',a.tog)]);
    a.rack=h('div',{class:'card rackcard fxcard','data-adv-rack':String(s.id)},[h('h3',{text:s.name}),flow,h('p',{class:'hint',text:'Your headphones follow the same path, without Clear voice or voice changer (voice chat and stream only).'}),mon,go])}
  return a}
function toggleAdvEq(a){
  var box=$('adv-eq');
  if(advEqId===a.id){advEqId=null;box.hidden=true;box.textContent='';return}
  advEqId=a.id;box.textContent='';
  var x=h('button',{class:'btn',type:'button',text:'Close','aria-label':'Close the equalizer: '+a.name});x.addEventListener('click',function(){toggleAdvEq(a)});
  box.appendChild(h('div',{class:'eqdhead'},[h('h3',{text:'Equalizer: '+a.name}),x]));box.appendChild(a.teq.root);box.hidden=false}
function updateAdv(a,s){
  paintRoute(a.route,s);a.strip.classList.toggle('off',!!s.offline);a.strip.classList.toggle('unplug',!!s.lost);if(a.other)a.other.update(s);
  var d=srcDb(s);setVM2(a.meter,d);a.lvl.textContent=d<=-90?'−∞':d.toFixed(0).replace('-','−');
  [[a.fh,'head_db'],[a.fs,'stream_db']].forEach(function(p){p[0].sl.setDb(s[p[1]]);if(!p[0].sl.busy())p[0].val.textContent=fmt(s[p[1]])+' dB'});
  a.mh.setAttribute('aria-pressed',s.head_mute?'true':'false');a.ms.setAttribute('aria-pressed',s.stream_mute?'true':'false');
  if(a.mini){if(s.teq)a.mini.setTeq(s.teq);else if(s.fx)a.mini.setFx(s.fx)}
  if(a.teq&&s.teq)a.teq.update(s.teq);
  if(a.fx&&s.fx){for(var k in a.tog){var on=!!s.fx[k];a.tog[k].setAttribute('aria-pressed',on?'true':'false');a.tog[k].classList.toggle('on',on)}}
  if(a.samples)a.samples.push(d)}
function renderAdv(st){
  var list=st.sources;
  var key=list.map(function(s){return s.id+':'+s.name+':'+(s.fx?1:0)+(s.teq?1:0)+(s.has_icon?1:0)}).join('|');
  if(key!==advKey){advKey=key;var box=$('adv-strips');box.textContent='';advs=list.map(buildAdv);
    advs.forEach(function(a,i){a.name=list[i].name;box.appendChild(a.strip)});restoreFocus();
    if(advEqId!==null){var keep=advs.filter(function(a){return a.id===advEqId&&a.teq})[0];var db=$('adv-eq');db.textContent='';db.hidden=true;var id=advEqId;advEqId=null;if(keep&&id===keep.id)toggleAdvEq(keep)}
    var rk=$('adv-rack');rk.textContent='';var any=false;advs.forEach(function(a){if(a.rack){any=true;rk.appendChild(a.rack)}});
    if(!any)rk.appendChild(h('div',{class:'empty',text:'No source with effects: the engine found no mic.'}))}
  list.forEach(function(s,i){updateAdv(advs[i],s)});}

/* ---- ajouter une source (application, jeu ou périphérique) ---- */
var addMode='app',loadSeq=0;
var ADD_HELP={
 app:'Soriq captures the app’s sound, and Windows keeps playing it too. To avoid hearing it twice, set its Windows output to a device you don’t listen to (Settings › System › Sound › Volume mixer).',
 dev:'Mic, virtual cable, sound card… Soriq mixes this device like the other sources (without voice effects, which are for the mic).'};
var candKey='',lastAuto=null;
function loadCandidates(silent){
  var mine=++loadSeq,box=$('add-list'),app=addMode==='app';
  $('add-help').textContent=ADD_HELP[addMode];$('h-add').textContent=app?'Detected apps and games':'Available audio devices';
  api('GET',app?'/v1/apps':'/v1/devices').then(function(r){
    if(mine!==loadSeq)return;
    var list=app?r.apps:r.devices;
    var ign=lastAuto&&lastAuto.ignored?lastAuto.ignored:[];
    var key=addMode+JSON.stringify([list.map(function(c){return[c.key,c.name,c.added,c.active]}),ign]);
    if(key===candKey&&box.childNodes.length)return;                       // rien n'a changé : on ne touche pas à la liste (pas de clignotement, le focus reste)
    candKey=key;
    var fk=document.activeElement&&document.activeElement.dataset?document.activeElement.dataset.ckey:'';
    box.textContent='';
    if(!list.length){box.appendChild(h('div',{class:'empty',text:app?'No app is playing sound. Launch Spotify, Discord or your game: it shows up here.':'No audio device found.'}));return}
    list.forEach(function(c){
      var b=h('button',{class:'btn',type:'button','aria-label':(c.added?'Already added: ':'Add ')+c.name,text:c.added?'Already added':'Add'});
      b.dataset.ckey=c.key;
      if(c.added)b.disabled=true;
      b.addEventListener('click',function(){b.disabled=true;send('POST','/v1/sources/add',{kind:app?'app':'device',key:c.key,name:c.name}).then(function(){refreshNow();loadCandidates()}).catch(function(){b.disabled=false})});
      var ignored=app&&!c.added&&ign.indexOf(c.name.toLowerCase())>=0;
      var sub=app?(c.active?'playing sound · ':'silent · ')+'process '+c.key:(c.active?'available':'inactive');
      var txt=h('div',null,[h('b',{text:c.name}),h('small',{class:c.active?'live':'idle',text:sub+(ignored?' · removed by you: auto-add ignores it':'')})]);
      var act=[b];
      if(ignored){var fb=h('button',{class:'btn',type:'button',text:'Allow again','aria-label':'Allow auto-add again for '+c.name});fb.addEventListener('click',function(){autoStamp=Date.now();send('POST','/v1/auto_add',{forget:c.name.toLowerCase()}).then(function(r){autoStamp=Date.now();renderAuto(r);loadCandidates()}).catch(function(){})});act.unshift(fb)}
      box.appendChild(h('div',{class:'addrow',role:'listitem'},[h('div',{class:'who'},[app?avatar(c.name,c.icon||''):glyphBox(c.name,'device'),txt]),h('div',{class:'addact'},act)]))});
    if(fk){var again=box.querySelector('[data-ckey="'+fk.replace(/"/g,'')+'"]');if(again&&!again.disabled)again.focus()}
  }).catch(function(e){if(silent===true||mine!==loadSeq||String(e.message)==='401')return;box.textContent='';candKey='';box.appendChild(h('div',{class:'empty',text:'List unavailable right now: '+e.message}))})}
function setAddMode(m){addMode=m;$('add-app').setAttribute('aria-pressed',m==='app'?'true':'false');$('add-dev').setAttribute('aria-pressed',m==='dev'?'true':'false');loadCandidates()}
$('add-app').addEventListener('click',function(){setAddMode('app')});
$('add-dev').addEventListener('click',function(){setAddMode('dev')});
$('add-refresh').addEventListener('click',function(){candKey='';loadCandidates()});
/* la liste se met à jour toute seule : les applications toutes les 2 s, les périphériques toutes les 5 s (le bouton « Actualiser » reste, au cas où) */
var candTick=0;setInterval(function(){candTick++;if(document.hidden)return;if(addMode==='app'||candTick%3===0)loadCandidates(true)},2000);

/* ---- ajout automatique des applications qui jouent du son ---- */
var autoKey='',autoStamp=0;   // autoStamp : instant du dernier changement fait ici ; un état demandé AVANT ne doit pas le défaire (le bouton ne clignote pas)
var AUTO_HELP_OFF='Automatically adds the apps that play sound, with their settings. Off by default.';
var AUTO_HELP_ON='On: an app that has been playing sound for 2 seconds gets added. Streaming software (OBS, Streamlabs, Meld Studio…) never is. An app you removed does not come back.';
function renderAuto(a){
  var box=$('auto-box');lastAuto=a;
  if(!a){box.hidden=true;return}
  var key=JSON.stringify([a.on,a.limit,a.ignored]);if(key===autoKey)return;autoKey=key;
  box.hidden=false;var t=$('auto-toggle');t.setAttribute('aria-pressed',a.on?'true':'false');t.classList.toggle('on',!!a.on);
  $('auto-help').textContent=a.on?AUTO_HELP_ON:AUTO_HELP_OFF;
  $('auto-limit').hidden=!(a.on&&a.limit);
  var ib=$('auto-ign-box'),il=$('auto-ign');il.textContent='';ib.hidden=!a.ignored.length;
  a.ignored.forEach(function(x){var b=h('button',{class:'btn',type:'button',text:'Allow again '+x,'aria-label':'Allow again '+x});b.addEventListener('click',function(){autoStamp=Date.now();send('POST','/v1/auto_add',{forget:x}).then(function(r){autoStamp=Date.now();renderAuto(r)}).catch(function(){})});il.appendChild(b)});
  if(a.ignored.length>1){var all=h('button',{class:'btn',type:'button',text:'Allow all again'});all.addEventListener('click',function(){autoStamp=Date.now();send('POST','/v1/auto_add',{forget:'all'}).then(function(r){autoStamp=Date.now();renderAuto(r)}).catch(function(){})});il.appendChild(all)}}
/* ---- pistes mémorisées : applications présentes à la fermeture, pas encore revenues ---- */
var waitKey='',waitStamp=0;
function renderWaiting(w){
  var box=$('wait-box');
  if(!w||!w.length){box.hidden=true;waitKey='';$('wait-list').textContent='';return}
  var key=JSON.stringify(w);if(key===waitKey)return;waitKey=key;box.hidden=false;var l=$('wait-list');l.textContent='';
  w.forEach(function(x){var b=h('button',{class:'btn',type:'button',text:'Forget track '+x,'aria-label':'Forget track '+x});b.addEventListener('click',function(){waitStamp=Date.now();send('POST','/v1/waiting/forget',{name:x}).then(function(r){waitStamp=Date.now();renderWaiting(r.waiting)}).catch(function(){})});l.appendChild(b)})}
$('auto-toggle').addEventListener('click',function(){autoStamp=Date.now();send('POST','/v1/auto_add',{on:'toggle'}).then(function(r){autoStamp=Date.now();renderAuto(r);loadCandidates()}).catch(function(){})});


/* ---- plugins VST3 sur le micro (4 emplacements) ---- */
var vstAsked=false,vstKey='',vstData=null,vstPlugins=null,vstOpen={},vstPick={},vstStamp=0;
function vstBase(i){return '/v1/vst/slots/'+i}
function vstDo(i,q){vstStamp=Date.now();return send('POST',vstBase(i),q).then(function(r){vstStamp=Date.now();renderVst(r,true);return r})}
function vstFmt(v){return (Math.round(v*1000)/10).toFixed(1)+' %'}
function vstLoadPlugins(rescan){return api('GET','/v1/vst/plugins',rescan?{rescan:'1'}:null).then(function(r){vstPlugins=r.plugins;vstKey='';if(vstData)renderVst(vstData,true)}).catch(function(){})}
function vstSlotCard(s){
  var i=s.i,card=h('div',{class:'vstslot',role:'group','aria-label':'Slot '+(i+1)});
  var title=s.state==='empty'?'Slot '+(i+1)+' · empty':'Slot '+(i+1)+' · '+(s.name||s.file);
  var ttl=h('div',{class:'vstt'},[h('h3',{text:title})]),head=h('div',{class:'vsthead'},[h('span',{class:'vstnum','aria-hidden':'true',text:String(i+1)}),ttl]);card.appendChild(head);
  card.classList.add('st-'+s.state);if(s.state==='ok'&&!s.on)card.classList.add('off');
  if(s.state==='empty'){
    ttl.appendChild(h('p',{class:'sub',text:'Pick a plugin in the list.'}));
    var list=vstPlugins||[];
    if(!list.length){card.appendChild(h('p',{class:'warn',text:vstPlugins===null?'Looking for plugins…':'No VST3 plugin found. Open “Where to look for plugins” below to add a folder.'}));return card}
    var sel=h('select',{'aria-label':'Plugin for slot '+(i+1)});
    list.forEach(function(p,k){var o=h('option',{value:String(k),text:p.name});sel.appendChild(o)});
    sel.value=vstPick[i]!==undefined?String(vstPick[i]):'0';sel.addEventListener('change',function(){vstPick[i]=parseInt(sel.value,10)});
    var go=h('button',{class:'btn',type:'button',text:'Load'});
    var bar=h('div',{class:'bar'},[sel,go]);card.appendChild(bar);
    go.addEventListener('click',function(){
      var p=list[parseInt(sel.value,10)];if(!p)return;go.disabled=true;
      api('GET','/v1/vst/classes',{path:p.path}).then(function(r){
        var cl=r.classes||[];
        if(cl.length<=1){go.disabled=false;return vstDo(i,{path:p.path,effect:cl.length?cl[0].index:0,effect_name:cl.length?cl[0].name:''})}
        go.disabled=false;sel.hidden=true;go.hidden=true;
        var s2=h('select',{'aria-label':'Effect to load from this file'});cl.forEach(function(c){s2.appendChild(h('option',{value:String(c.index),text:c.name+(c.vendor?' — '+c.vendor:'')}))});
        var g2=h('button',{class:'btn',type:'button',text:'Load this effect'});
        g2.addEventListener('click',function(){var c=cl.filter(function(x){return String(x.index)===s2.value})[0]||cl[0];g2.disabled=true;vstDo(i,{path:p.path,effect:c.index,effect_name:c.name}).catch(function(){g2.disabled=false})});
        bar.appendChild(h('span',{class:'warn',text:'This file contains '+cl.length+' effects:'}));bar.appendChild(s2);bar.appendChild(g2)
      }).catch(function(e){go.disabled=false;if(String(e.message)==='401')return;vstDo(i,{path:p.path}).catch(function(){})})});   // l'examen des effets a échoué : on laisse l'emplacement montrer l'erreur (Réessayer / Retirer)
    return card}
  if(s.state==='loading'){ttl.appendChild(h('p',{class:'sub',text:'Loading the plugin… (checked separately before being opened)'}));return card}
  var subTxt=(s.vendor?s.vendor+' · ':'')+s.file+(s.state==='ok'?' · '+s.params+' setting'+(s.params>1?'s':''):'');
  ttl.appendChild(h('p',{class:'sub',text:subTxt}));
  if(s.state==='error'){
    card.appendChild(h('p',{class:'err',role:'alert',text:s.error||'This plugin could not be loaded.'}));
    var b1=h('button',{class:'btn',type:'button',text:'Try again'});b1.addEventListener('click',function(){vstDo(i,{retry:'1'}).catch(function(){})});
    var b2=h('button',{class:'btn',type:'button',text:'Remove'});b2.addEventListener('click',function(){vstDo(i,{clear:'1'}).catch(function(){})});
    card.appendChild(h('div',{class:'bar'},[b1,b2]));return card}
  var bar2=h('div',{class:'bar'});
  var on=h('button',{class:'btn marche'+(s.on?' on':''),type:'button','aria-pressed':s.on?'true':'false','aria-label':'Plugin '+(s.name||s.file)+' on'},[icon(ICO_POW,18),document.createTextNode(s.on?'Active':'Off')]);
  on.addEventListener('click',function(){vstDo(i,{on:'toggle'}).catch(function(){})});head.appendChild(on);
  var hd=h('button',{class:'btn chip',type:'button','aria-pressed':s.head?'true':'false','aria-label':'In my headphones too',text:'In my headphones too'});
  hd.addEventListener('click',function(){vstDo(i,{head:'toggle'}).catch(function(){})});bar2.appendChild(hd);
  var pr=h('button',{class:'btn',type:'button','aria-expanded':vstOpen[i]?'true':'false',text:vstOpen[i]?'Hide settings':'Settings'});
  pr.addEventListener('click',function(){vstOpen[i]=!vstOpen[i];vstKey='';if(vstData)renderVst(vstData,true)});bar2.appendChild(pr);
  if(s.editor){var ed=h('button',{class:'btn',type:'button',text:s.editor_open?'Close the plugin window':'Plugin window'});
    ed.addEventListener('click',function(){vstStamp=Date.now();send('POST',vstBase(i)+'/editor',{open:s.editor_open?'0':'1'}).then(function(r){vstStamp=Date.now();renderVst(r,true)}).catch(function(){})});bar2.appendChild(ed)}
  var rm=h('button',{class:'btn',type:'button',text:'Remove','aria-label':'Remove '+(s.name||s.file)});rm.addEventListener('click',function(){delete vstOpen[i];vstDo(i,{clear:'1'}).catch(function(){})});bar2.appendChild(rm);
  card.appendChild(bar2);
  if(s.head){card.appendChild(h('p',{class:'warn',text:s.head_ready?(s.latency_ms>0?'In your headphones: '+String(s.latency_ms)+' ms of delay added by this plugin (on top of the other ticked plugins).':'In your headphones: this plugin adds no delay.'):'Preparing the headphone version…'}))}
  else if(s.latency_ms>0){card.appendChild(h('p',{class:'warn',text:'This plugin adds '+String(s.latency_ms)+' ms to voice chat and stream (not to your headphones).'}))}
  if(s.error)card.appendChild(h('p',{class:'err',role:'alert',text:s.error}));
  if(vstOpen[i]){var box=h('div',{class:'vstparams'});card.appendChild(box);vstLoadParams(i,box)}
  return card}
function vstLoadParams(i,box){
  api('GET',vstBase(i)+'/params').then(function(r){
    box.textContent='';var ps=r.params||[];
    if(!ps.length){box.appendChild(h('p',{class:'warn',text:'This plugin exposes no settings: use its window.'}));return}
    ps.forEach(function(p){
      var val=h('span',{text:(p.text||vstFmt(p.v))+(p.units&&p.text.indexOf(p.units)<0?' '+p.units:'')});
      var sl=slider({min:0,max:1,step:p.steps>0?1/p.steps:0.001,value:p.v,label:p.title,onInput:function(v){send('POST',vstBase(i)+'/param',{id:p.id,v:v}).catch(function(){})},onLive:function(v){val.textContent=vstFmt(v)}});
      box.appendChild(h('div',{class:'vstparam'},[h('b',{text:p.title}),sl,val]))})
  }).catch(function(e){box.textContent='';box.appendChild(h('p',{class:'err',text:'Settings unavailable: '+e.message}))})}
function renderVst(v,force){
  var sec=$('sec-vst');vstData=v;
  if(!v){sec.hidden=true;return}
  sec.hidden=false;
  if(vstPlugins===null&&!vstAsked){vstAsked=true;vstLoadPlugins(false)}   // seulement quand le moteur a des plugins VST3 (sinon la route n'existe pas : une erreur dans la console)
  var key=JSON.stringify([v.notice,v.dirs,v.slots,vstPlugins&&vstPlugins.length]);
  if(!force&&key===vstKey)return;
  var focus=document.activeElement&&document.activeElement.closest&&document.activeElement.closest('#sec-vst');   // une liste qui se déroule ne doit pas être refermée par la mise à jour
  if(!force&&focus&&(document.activeElement.tagName==='SELECT'||document.activeElement.tagName==='INPUT'))return;
  vstKey=key;
  var nt=$('vst-note');nt.hidden=!v.notice;$('vst-note-t').textContent=v.notice||'';
  var box=$('vst-slots');box.textContent='';v.slots.forEach(function(s){box.appendChild(vstSlotCard(s))});
  var dl=$('vst-dirs');dl.textContent='';
  v.dirs.forEach(function(d){var row=h('div',{class:'d'},[h('span',{text:d.path+(d.user?'':' (usual)')})]);
    if(d.user){var b=h('button',{class:'btn',type:'button',text:'Remove','aria-label':'Remove folder '+d.path});b.addEventListener('click',function(){send('POST','/v1/vst/folders',{remove:d.path}).then(function(r){renderVst(r,true);vstLoadPlugins(true)}).catch(function(){})});row.appendChild(b)}
    dl.appendChild(row)})}
$('vst-note-ok').addEventListener('click',function(){send('POST','/v1/vst/dismiss').then(function(r){renderVst(r,true)}).catch(function(){})});
$('vst-dir-add').addEventListener('click',function(){var inp=$('vst-dir-in'),p=inp.value.trim();if(!p)return;send('POST','/v1/vst/folders',{add:p}).then(function(r){inp.value='';renderVst(r,true);vstLoadPlugins(true)}).catch(function(){})});
$('vst-rescan').addEventListener('click',function(){vstLoadPlugins(true)});


/* ---- section « Dans OBS » : ce que chaque piste envoie dans le stream (le mode d'emploi OBS est dans l'assistant) ---- */
var obsKey='';
function obsDeviceText(s,routing){
  if(s.kind==='test')return 'Internal test signal (no device)';
  if(s.kind==='mic'&&/^soundboard$/i.test(s.orig_name))return 'Soriq pads (no device)';
  if(s.kind==='mic')return routing&&routing.mic?routing.mic:'Soriq mic';
  if(s.kind==='device')return s.orig_name;
  if(s.kind==='app')return 'App “'+s.orig_name+'” (sound taken before your Windows output)';
  return s.orig_name}
function obsState(s){
  if(s.stream_mute)return{t:'Off',off:true};
  if(s.stream_db<=-59)return{t:'Silence',off:true};
  if(OBS_ON&&s.to_obs===false)return{t:s.to_stream===false?'Nowhere (neither voice chat nor stream)':'Not in the stream',off:true};
  if(OBS_ON&&s.to_stream===false)return{t:'Stream only ('+fmt(s.stream_db)+' dB)',off:false};
  return{t:(OBS_ON?'Voice chat and stream (':'In voice chat (')+fmt(s.stream_db)+' dB)',off:false}}
function av(text,big){var ch=Array.from(String(text||'?').trim())[0]||'?';ch=ch.toUpperCase();return h('i',{class:'av pc'+(ch.charCodeAt(0)%5)+(big?' big':''),'data-l':ch,'aria-hidden':'true'})}
var MIX_ICON=['M6 4v16','M12 4v16','M18 4v16','M4 9h4','M10 15h4','M16 8h4'];

/* ---- Stream : niveaux réels de chaque source dans le stream ---- */
function renderObs(st){
  var sec=$('sec-obs'),r=st.routing;
  if(!r){sec.hidden=true;return}
  sec.hidden=false;
  var key=JSON.stringify([r,st.sources.map(function(s){return[s.id,s.name,s.orig_name,s.kind,s.stream_mute,Math.round(s.stream_db*2),s.to_stream,s.to_obs,s.to_vod]})]);
  if(key===obsKey)return;obsKey=key;
  var box=$('obs-body');box.textContent='';
  $('obs-intro').textContent=r.obs?'What your streaming software receives, source by source. “Sends to” (on each card) picks whether a source goes to voice chat, stream or both.':'What your streaming software receives, source by source.';
  var tb=h('tbody');
  st.sources.forEach(function(s){var o=obsState(s);if(r.vod&&!o.off&&s.to_vod===false)o={t:o.t+' · not in the VOD',off:false};tb.appendChild(h('tr',{},[h('td',{},[h('span',{class:'otn'},[av(s.name),h('span',{text:s.name})])]),h('td',{text:obsDeviceText(s,r)}),h('td',{class:'st'+(o.off?' off':''),text:o.t})]))});
  var panel=box;
  panel.appendChild(h('table',{'aria-label':'Soriq tracks and their device',class:'obstab'},[h('thead',{},[h('tr',{},[h('th',{scope:'col',text:'Soriq track'}),h('th',{scope:'col',text:'Device or app'}),h('th',{scope:'col',text:OBS_ON?'In the stream?':'In voice chat?'})])]),tb]));
  panel.appendChild(h('p',{class:'hint',text:'Everything arrives mixed on a single input of your streaming software. One input per source is not planned.'}))
  panel.appendChild(vodHelp(r))}
/* VOD sans musique : comment la brancher. La 3e sortie porte le live sans les pistes retirées avec « VOD ». */
function vodHelp(r){
  var box=h('div',{class:'vodhelp',id:'vod-help'},[h('h3',{class:'sub',text:'VOD without music'})]);
  if(!r.vod){box.appendChild(h('p',{class:'hint',text:'For a replay without music, Soriq needs one more virtual cable. Install it, then pick it in Settings › Audio, on the “VOD output” line.'}));
    var go=h('button',{class:'btn',type:'button',id:'vod-go',text:'Go to Settings › Audio'});go.addEventListener('click',function(){setTab='audio';setKey=''});box.appendChild(go);return box}
  box.appendChild(h('p',{class:'hint',text:'The VOD gets the stream minus the tracks with “VOD” unchecked (music is unchecked by default). In your streaming software, for example OBS Studio:'}));
  box.appendChild(h('ol',{class:'hint vodsteps'},[
    h('li',{text:'Settings › Output: switch to “Advanced” mode and tick “Twitch VOD Track”.'}),
    h('li',{text:'Add an “Audio Input Capture” source and pick: '+(r.vod_other_end||r.vod)+'.'}),
    h('li',{text:'Advanced Audio Properties: the stream capture on track 1 only, the VOD capture on track 2 only.'})]));
  box.appendChild(h('p',{class:'hint',text:'The Twitch VOD track only exists on Twitch.'}));
  return box}

/* ---- page Voix : la chaîne d'effets du micro, molettes accessibles ---- */
var KARC=113.1,voiceKey='',voice=null;
function karcPt(a){var r=a*Math.PI/180;return (32+24*Math.cos(r)).toFixed(1)+' '+(32+24*Math.sin(r)).toFixed(1)}
function knob(o){ // {label,aria,min,max,step,unit,tone,onInput}
  var val=h('span',{class:'kv',text:'—'}),k={};
  var paintHook=null;
  var sl=slider({min:o.min,max:o.max,step:o.step,value:o.min,label:o.aria,onLive:function(v){val.textContent=numTxt(v,o.unit);paint();if(paintHook)paintHook()},onInput:o.onInput});
  var svg=document.createElementNS(NSV,'svg');svg.setAttribute('viewBox','0 0 64 64');svg.setAttribute('aria-hidden','true');svg.setAttribute('focusable','false');
  function path(c){var e=document.createElementNS(NSV,'path');e.setAttribute('d','M'+karcPt(135)+'A24 24 0 1 1 '+karcPt(405));e.setAttribute('class',c);return e}
  var tr=path('ktrack'),fl=path('kfill'),face=document.createElementNS(NSV,'circle'),tk=document.createElementNS(NSV,'line');
  face.setAttribute('cx','32');face.setAttribute('cy','32');face.setAttribute('r','16');face.setAttribute('class','kface');
  tk.setAttribute('x1','32');tk.setAttribute('y1','19');tk.setAttribute('x2','32');tk.setAttribute('y2','26');tk.setAttribute('class','ktick');
  fl.setAttribute('stroke-dasharray','0 200');
  [tr,fl,face,tk].forEach(function(n){svg.appendChild(n)});
  function pr(){var mn=parseFloat(sl.min),mx=parseFloat(sl.max),f=mx>mn?(parseFloat(sl.value)-mn)/(mx-mn):0;return Math.max(0,Math.min(1,f))}
  function paint(){var f=pr();fl.setAttribute('stroke-dasharray',(KARC*f).toFixed(1)+' 200');tk.setAttribute('transform','rotate('+(-135+270*f).toFixed(1)+' 32 32)')}
  var w=h('div',{class:'knob '+(o.tone||'')},[h('div',{class:'kdial'},[svg,sl]),h('span',{class:'kl',text:o.label}),val]),drag=null,mn=o.min,mx=o.max;
  function clampStep(v){v=Math.max(mn,Math.min(mx,v));return Math.round(v/o.step)*o.step}
  function nudge(v){v=parseFloat(clampStep(v).toFixed(4));if(v!==parseFloat(sl.value)){sl.value=v;sl.dispatchEvent(new Event('input',{bubbles:true}))}}
  w.addEventListener('pointerdown',function(e){if(e.button)return;try{w.setPointerCapture(e.pointerId)}catch(x){}drag={y:e.clientY,v:parseFloat(sl.value)};sl.focus({preventScroll:true});e.preventDefault()});
  w.addEventListener('pointermove',function(e){if(drag)nudge(drag.v+(drag.y-e.clientY)/160*(mx-mn))});
  function end(){if(!drag)return;drag=null;sl.dispatchEvent(new Event('change'))}
  w.addEventListener('pointerup',end);w.addEventListener('pointercancel',end);
  var wt=0;w.addEventListener('wheel',function(e){e.preventDefault();var n=Math.max(1,Math.round((mx-mn)*.02/o.step));nudge(parseFloat(sl.value)+(e.deltaY<0?1:-1)*n*o.step);clearTimeout(wt);wt=setTimeout(function(){sl.dispatchEvent(new Event('change'))},250)},{passive:false});
  k.el=w;k.sl=sl;k.val=val;k.unit=o.unit;k.paint=paint;k.onPaint=function(f){paintHook=f};
  k.setValue=function(v){sl.setValue(v);if(!sl.busy())val.textContent=numTxt(v,o.unit);paint()};
  paint();return k}
var ICO_NR=['M12 3l1.8 4.2L18 9l-4.2 1.8L12 15l-1.8-4.2L6 9l4.2-1.8z','M18 15l.9 2.1L21 18l-2.1.9L18 21l-.9-2.1L15 18l2.1-.9z'],ICO_SWAP=['M7 7h11','M15 4l3 3-3 3','M17 17H6','M9 14l-3 3 3 3'],ICO_GATE=['M3 12h3l2-6 3 12 2-8 1.5 2H21'],ICO_COMP=['M4 18v-4','M8 18V8','M12 18V6','M16 18v-8','M20 18v-5'],ICO_ECHO=[circ(12,12,3),circ(12,12,7),circ(12,12,10)],ICO_REV=['M3 12h2','M7 8v8','M11 5v14','M15 8v8','M19 10v4'],ICO_POW=['M12 3v9','M6.4 6.6a8 8 0 1 0 11.2 0'];
var TONES=['pink','cyan','violet','blue'];
var VMODS=[
 {on:'nr_on',t:'Clear voice (AI)',sub:'voice chat and stream only · +20 ms',ic:ICO_NR,tone:'pink',tabs:'chain',k:[['nr_amount_pct','Strength',0,100,5,'%']]},
 {on:'voice_on',t:'Voice changer',sub:'voice chat and stream · +50 ms',ic:ICO_SWAP,tone:'violet',tabs:'chain voice',k:[['voice_pitch_st','Pitch',-12,12,.5,'semitones'],['voice_formant_st','Tone',-6,6,.5,'semitones']],pre:'voice'},
 {on:'gate_on',t:'Noise gate',sub:'cuts noise between words',ic:ICO_GATE,tone:'cyan',tabs:'chain',k:[['gate_threshold_db','Threshold',-90,0,1,'dBFS'],['gate_attack_ms','Attack',.1,100,.1,'ms'],['gate_release_ms','Release',5,2000,5,'ms'],['gate_range_db','Reduction',-90,0,1,'dB']]},
 {on:'eq_on',t:'3-band equalizer',sub:'lows, mids, highs',ic:MIX_ICON,tone:'violet',tabs:'chain',eq:true,k:[['eq_low_db','Lows',-18,18,.5,'dB'],['eq_mid_db','Mids',-18,18,.5,'dB'],['eq_mid_hz','Mid freq.',200,8000,10,'Hz'],['eq_high_db','Highs',-18,18,.5,'dB']]},
 {on:'comp_on',t:'Compressor',sub:'a more even voice',ic:ICO_COMP,tone:'blue',tabs:'chain',k:[['comp_threshold_db','Threshold',-60,0,1,'dBFS'],['comp_ratio','Strength',1,20,.5,':1'],['comp_attack_ms','Attack',.1,200,.1,'ms'],['comp_release_ms','Release',5,2000,5,'ms'],['comp_makeup_db','Gain',0,24,.5,'dB']]},
 {vst:true},
 {on:'echo_on',t:'Echo',sub:'repeats',ic:ICO_ECHO,tone:'cyan',tabs:'chain amb',k:[['echo_time_ms','Time',20,1000,10,'ms'],['echo_feedback_pct','Repeats',0,90,5,'%'],['echo_mix_pct','Amount',0,100,5,'%'],['echo_damp_pct','Softer highs',0,100,5,'%']],pre:'echo'},
 {on:'reverb_on',t:'Reverb',sub:'room echo',ic:ICO_REV,tone:'violet',tabs:'chain amb',k:[['reverb_mix_pct','Amount',0,100,5,'%'],['reverb_size_pct','Size',0,100,5,'%'],['reverb_damp_pct','Softer highs',0,100,5,'%'],['reverb_predelay_ms','Delay',0,200,5,'ms']],pre:'room'}
];
var VTABS=[['chain','Chain'],['voice','Change voice'],['amb','Ambience'],['vst','VST3 plugins']];
function eqCurve(){var svg=document.createElementNS(NSV,'svg');svg.setAttribute('viewBox','0 0 200 70');svg.setAttribute('aria-hidden','true');svg.setAttribute('focusable','false');svg.setAttribute('class','eqc');
  var g=document.createElementNS(NSV,'path');g.setAttribute('class','eqgrid');g.setAttribute('d','M0 35H200M50 0V70M100 0V70M150 0V70');
  var c=document.createElementNS(NSV,'path');c.setAttribute('class','eqline');svg.appendChild(g);svg.appendChild(c);
  var dots=[0,1,2].map(function(){var d=document.createElementNS(NSV,'circle');d.setAttribute('r','4.5');d.setAttribute('class','eqdot');svg.appendChild(d);return d});
  return {svg:svg,set:function(lo,mi,hi){var xs=[28,100,172],ys=[lo,mi,hi].map(function(db){return 35-Math.max(-18,Math.min(18,db))/18*28});
    c.setAttribute('d','M0 '+ys[0].toFixed(1)+'L'+xs[0]+' '+ys[0].toFixed(1)+'C'+(xs[0]+36)+' '+ys[0].toFixed(1)+' '+(xs[1]-36)+' '+ys[1].toFixed(1)+' '+xs[1]+' '+ys[1].toFixed(1)+'C'+(xs[1]+36)+' '+ys[1].toFixed(1)+' '+(xs[2]-36)+' '+ys[2].toFixed(1)+' '+xs[2]+' '+ys[2].toFixed(1)+'L200 '+ys[2].toFixed(1));
    dots.forEach(function(d,i){d.setAttribute('cx',xs[i]);d.setAttribute('cy',ys[i].toFixed(1))})}}}
function buildVoice(src){
  var box=$('voice-chain'),tabs=$('vtabs');box.textContent='';tabs.textContent='';
  var v={id:src.id,mods:[],pre:[],tog:{},kn:{},vst:$('sec-vst')};
  VTABS.forEach(function(t,i){var b=h('button',{class:'vtab',type:'button',role:'tab','aria-selected':i?'false':'true',tabindex:i?'-1':'0','data-vtab':t[0],text:t[1]});b.addEventListener('click',function(){pickVTab(t[0])});
    b.addEventListener('keydown',function(e){var d=e.key==='ArrowRight'?1:e.key==='ArrowLeft'?-1:0;if(!d)return;e.preventDefault();var n=VTABS[(i+d+VTABS.length)%VTABS.length][0];pickVTab(n);tabs.querySelector('[data-vtab="'+n+'"]').focus()});tabs.appendChild(b)});
  tabs.hidden=false;
  VMODS.forEach(function(m){
    if(m.vst){if(v.vst){v.vst.classList.add('vmodsec');v.vst.setAttribute('data-in','chain vst');box.appendChild(v.vst)}return}
    var on=h('button',{class:'btn marche',type:'button','aria-pressed':'false','aria-label':'On: '+m.t+' (Voice page)'},[icon(ICO_POW,20),h('span',{text:'On'})]);
    on.addEventListener('click',function(){var q={};q[m.on]='toggle';send('POST','/v1/sources/'+src.id+'/fx',q).then(refreshNow).catch(function(){})});v.tog[m.on]=on;
    var card=h('div',{class:'vmod t-'+m.tone,'data-in':m.tabs,'data-mod':m.on});
    var head=h('div',{class:'vhead'},[h('span',{class:'vico'},[icon(m.ic,30)]),h('div',{class:'vtitle'},[h('h3',{text:m.t}),h('small',{text:m.sub})])]);
    var knobs=h('div',{class:'vknobs'}),eq=null;
    if(m.eq){eq=eqCurve();knobs.appendChild(h('div',{class:'eqwrap'},[eq.svg]))}
    m.k.forEach(function(f,i){var kn=knob({label:f[1],aria:'Voice · '+m.t+' · '+f[1],min:f[2],max:f[3],step:f[4],unit:f[5],tone:TONES[(i+(m.eq?0:0))%3],onInput:function(val){var q={};q[f[0]]=val;send('POST','/v1/sources/'+src.id+'/fx',q).catch(function(){})}});
      if(eq)kn.onPaint(function(){eqSet()});v.kn[f[0]]=kn;knobs.appendChild(kn.el)});
    function eqSet(){if(eq)eq.set(parseFloat(v.kn.eq_low_db.sl.value),parseFloat(v.kn.eq_mid_db.sl.value),parseFloat(v.kn.eq_high_db.sl.value))}
    var kids=[head,knobs,on];card.appendChild(head);card.appendChild(knobs);card.appendChild(on);
    if(m.pre){var defs=m.pre==='voice'?VOICE_PRESETS:m.pre==='room'?ROOMS:ECHOES,lab=m.pre==='voice'?'Voice':m.pre==='room'?'Room':'Echo',wrap=h('div',{class:'vpre','data-pre':m.pre,role:'group','aria-label':'Presets: '+m.t});
      var toQ=m.pre==='voice'?function(d){return {voice_on:d[1],voice_pitch_st:d[2],voice_formant_st:d[3]}}:m.pre==='room'?function(d){return {reverb_on:1,reverb_size_pct:d[1],reverb_damp_pct:d[2],reverb_predelay_ms:d[3],reverb_mix_pct:d[4]}}:function(d){return {echo_on:1,echo_time_ms:d[1],echo_feedback_pct:d[2],echo_mix_pct:d[3],echo_damp_pct:d[4]}};
      var isOn=m.pre==='voice'?function(d,f){return d[1]?(f.voice_on&&near(f.voice_pitch_st,d[2])&&near(f.voice_formant_st,d[3])):!f.voice_on}:m.pre==='room'?function(d,f){return f.reverb_on&&near(f.reverb_size_pct,d[1])&&near(f.reverb_damp_pct,d[2])&&near(f.reverb_predelay_ms,d[3])&&near(f.reverb_mix_pct,d[4])}:function(d,f){return f.echo_on&&near(f.echo_time_ms,d[1])&&near(f.echo_feedback_pct,d[2])&&near(f.echo_mix_pct,d[3])&&near(f.echo_damp_pct,d[4])};
      defs.forEach(function(d){var b=h('button',{class:'btn chip',type:'button','aria-pressed':'false','aria-label':'Preset '+lab.toLowerCase()+': '+d[0]+' (Voice page)',text:d[0]});b.addEventListener('click',function(){send('POST','/v1/sources/'+src.id+'/fx',toQ(d)).then(refreshNow).catch(function(){})});wrap.appendChild(b);v.pre.push({btn:b,d:d,isOn:isOn})});
      card.appendChild(wrap)}
    v.mods.push({m:m,eqSet:eqSet});box.appendChild(card)});
  [['voice','fx_voice_monitor_on','Hear my voice','In your headphones too, instead of your direct voice: your headphones lag by 50 ms while this is on.'],['amb','fx_monitor_on','Hear echo and reverb','In your headphones too (your direct voice stays instant).']].forEach(function(d){
    var w=h('div',{class:'vmonitor','data-in':d[0]},[monitorSwitch(src,d[1],d[2],d[3],v.tog)]);box.appendChild(w)});
  return v}
function pickVTab(t){var box=$('voice-chain');box.setAttribute('data-tab',t);$('vtabs').querySelectorAll('.vtab').forEach(function(b){var on=b.getAttribute('data-vtab')===t;b.setAttribute('aria-selected',on?'true':'false');b.tabIndex=on?0:-1})}
function renderVoice(st){
  var src=null;(st.sources||[]).forEach(function(s){if(!src&&s.fx)src=s});
  if(!src){if(voice){voice=null;voiceKey=''}$('voice-empty').hidden=false;$('vtabs').hidden=true;return}
  $('voice-empty').hidden=true;
  if(!voice||voiceKey!==String(src.id)){voiceKey=String(src.id);voice=buildVoice(src)}
  var f=src.fx;var vt=$('vtabs').querySelector('[data-vtab="vst"]');if(vt&&voice.vst)vt.hidden=voice.vst.hidden;
  for(var k in voice.tog){var on=!!f[k];voice.tog[k].setAttribute('aria-pressed',on?'true':'false');voice.tog[k].classList.toggle('on',on)}
  for(var n in voice.kn){if(typeof f[n]==='number')voice.kn[n].setValue(f[n])}
  voice.mods.forEach(function(x){if(x.m.eq)x.eqSet()});
  voice.pre.forEach(function(p){var on=!!p.isOn(p.d,f);p.btn.setAttribute('aria-pressed',on?'true':'false');p.btn.classList.toggle('on',on)})}

/* ---- page Réglages : ce que le moteur sait vraiment (rien de factice) ---- */
var setKey='';
var ICO_LAYERS=['M12 3 3 8l9 5 9-5-9-5z','M3 12.5l9 5 9-5','M3 16.5l9 5 9-5'],ICO_REFRESH=['M21 12a9 9 0 1 1-3-6.7','M21 4v5h-5'],ICO_INFO=[circ(12,12,9),'M12 11v5','M12 8h.01'];
function sethead(ic,t,cls){return h('div',{class:'sethead'},[h('span',{class:'sico '+(cls||'')},[icon(ic,30)]),h('h3',{text:t})])}
function fld(label,value){return h('div',{class:'fld'},[h('dt',{text:label}),h('dd',{text:value||'—',title:value||''})])}
function deckRow(name,state,ok,ix){return h('div',{class:'deckrow'},[av(name,true),h('div',{},[h('b',{text:name}),h('small',{class:ok?'ok':'',text:state})])])}
var setTab='audio',appCfg=null,cfgBusy=false,quitAsk=false,cfgVer=0;
var SET_TABS=[['audio','Audio'],['profiles','Profiles'],['keys','Shortcuts'],['decks','Decks'],['obs','Stream'],['start','Startup'],['look','Appearance'],['about','About']];
function loadAppCfg(){if(cfgBusy)return;cfgBusy=true;api('GET','/v1/app/config').then(function(c){appCfg=c}).catch(function(){appCfg=false}).then(function(){cfgBusy=false;cfgVer++;setKey=''})}
function saveCfg(q){return api('POST','/v1/app/config',q).then(function(c){appCfg=c;return c})}   /* sans reconstruire le panneau : ce que tu viens de taper reste en place */
function lookGet(k,d){try{var v=localStorage.getItem(k);return v===null?d:v}catch(e){return d}}
function lookSet(k,v){try{localStorage.setItem(k,v)}catch(e){}}
function applyLook(){var z=parseFloat(lookGet('soriq-zoom','1'));if(!(z>=.8&&z<=1.5))z=1;document.documentElement.style.zoom=String(z);document.documentElement.classList.toggle('calm',lookGet('soriq-calm','0')==='1')}
function switchRow(label,hint,on,onToggle,id){
  var b=h('button',{class:'btn tgl',type:'button',role:'switch','aria-checked':on?'true':'false',id:id||'','aria-label':label});b.appendChild(h('span',{class:'knob','aria-hidden':'true'}));
  b.addEventListener('click',function(){var n=b.getAttribute('aria-checked')!=='true';b.setAttribute('aria-checked',n?'true':'false');onToggle(n,b)});
  return h('div',{class:'swrow'},[h('div',{},[h('b',{text:label}),h('small',{text:hint})]),b])}
function selectRow(label,list,cur,onChange,id,opt){
  var sel=h('select',{class:'setsel',id:id,'aria-label':label}),seen=false;
  if(opt&&opt.empty){var e0=h('option',{value:'',text:opt.empty});if(!cur){e0.selected=true;seen=true}sel.appendChild(e0)}
  var cab=opt&&opt.group?list.filter(isCableName):[],real=cab.length?list.filter(function(n){return !isCableName(n)}):list;
  function addOpt(n,into){var o=h('option',{value:n,text:n});if(n===cur){o.selected=true;seen=true}into.appendChild(o)}
  if(cab.length&&real.length){var g1=h('optgroup',{label:'Your hardware'}),g2=h('optgroup',{label:'Virtual cables (for Discord and your streaming software)'});real.forEach(function(n){addOpt(n,g1)});cab.forEach(function(n){addOpt(n,g2)});sel.appendChild(g1);sel.appendChild(g2)}
  else list.forEach(function(n){addOpt(n,sel)});
  if(!seen&&cur){var o=h('option',{value:cur,text:cur+' (not found)'});o.selected=true;sel.insertBefore(o,sel.firstChild)}
  sel.addEventListener('change',function(){onChange(sel.value)});
  return h('div',{class:'fld'},[h('label',{for:id,text:label,class:'fldl'}),sel])}
/* ---- raccourcis clavier globaux ---- */
var hkData=null,hkBusy=false,hkVer=0,hkCap=null,hkTimer=0,hkSwallow=0,hkSt=null;
var ICO_KEYS=['M3 6h18a1 1 0 0 1 1 1v10a1 1 0 0 1-1 1H3a1 1 0 0 1-1-1V7a1 1 0 0 1 1-1z','M6 10h.01','M10 10h.01','M14 10h.01','M18 10h.01','M7 14h10'];
var HK_MICRO=[['mic','Mute my mic','Others stop hearing you (voice chat and live), your headset monitoring stays as it is.'],
  ['talk','Push to talk','Mute your mic first: it opens for as long as you hold the key.'],
  ['hush','Hold to mute','Your mic is muted for as long as you hold the key, handy for coughing.'],
  ['cut','Mute all','Mutes every track. A second press puts things back.']];
var HK_FX=[['voice','Voice changer'],['preset:0',VOICE_PRESETS[0][0]],['preset:1',VOICE_PRESETS[1][0]],['preset:2',VOICE_PRESETS[2][0]],['preset:3',VOICE_PRESETS[3][0]],
  ['fx:nr_on','Clear voice (AI)'],['fx:gate_on','Noise gate'],['fx:eq_on','Brighter voice'],['fx:comp_on','Even voice'],['fx:reverb_on','Reverb'],['fx:echo_on','Echo'],
  ['fx:fx_voice_monitor_on','Hear my voice'],['fx:fx_monitor_on','Hear echo and reverb']];
var HK_HOLD=[['hold:preset:1',VOICE_PRESETS[1][0]],['hold:preset:2',VOICE_PRESETS[2][0]],['hold:preset:3',VOICE_PRESETS[3][0]],['hold:fx:reverb_on','Reverb'],['hold:fx:echo_on','Echo']];
var HK_TRACK=[['smute','Mute for others'],['hmute','Mute in my headphones'],['hup','Headphone volume up'],['hdown','Headphone volume down'],['sup','Voice chat volume up'],['sdown','Voice chat volume down'],['vocal','Toggle in voice chat'],['live','Toggle on stream'],['vod','Keep in the VOD or not'],['duck','Lower when I talk: yes or no'],['solo','Solo in my headphones']];
var HK_OUT=[['out:head_up','Headphone output up'],['out:head_down','Headphone output down'],['out:stream_up','Voice chat output up'],['out:stream_down','Voice chat output down'],['out:obs_up','Stream output up'],['out:obs_down','Stream output down'],
  ['out:duck','Ducking: on or off'],['out:limiter','Limiter'],['out:bass','Headphone bass boost'],['out:level','Headphone loudness leveling']];
var HK_APP=[['show','Open Soriq','Shows the Soriq window.'],['audio','Restart audio','When a device stops responding.']];
var hkOpen={micro:true};
var HK_NAMES={8:'Backspace',9:'Tab',13:'Enter key',19:'Pause',32:'Space',33:'Page Up',34:'Page Down',35:'End',36:'Home',37:'Left Arrow',38:'Up Arrow',39:'Right Arrow',40:'Down Arrow',45:'Insert',46:'Delete',145:'Scroll Lock'};
var HK_PAD={106:'*',107:'+',109:'-',110:'.',111:'/'};
function hkKeyName(vk,typed){
  if(HK_NAMES[vk])return HK_NAMES[vk];
  if(vk>=112&&vk<=135)return 'F'+(vk-111);
  if(vk>=96&&vk<=105)return 'Numpad '+(vk-96);
  if(HK_PAD[vk])return 'Numpad '+HK_PAD[vk];
  if((vk>=48&&vk<=57)||(vk>=65&&vk<=90))return String.fromCharCode(vk);
  return typed&&typed.length===1?typed.toUpperCase():(typed||'Key '+vk)}
function hkMods(m){return (m&2?'Ctrl + ':'')+(m&1?'Alt + ':'')+(m&4?'Shift + ':'')+(m&8?'Win + ':'')}
function hkLoad(){if(hkBusy)return;hkBusy=true;
  var none=function(){return{}};
  api('GET','/v1/hotkeys').then(function(k){return Promise.all([api('GET','/v1/pads').catch(none),api('GET','/v1/state').catch(none),api('GET','/v1/profiles').catch(none)]).then(function(r){
    hkData={items:k.items,obs:!!r[0].obs_on,vod:!!(r[1].master&&r[1].master.vod_on),profiles:(r[2]&&r[2].profiles)||[],pads:(r[0].pads||[]).map(function(x){return x.name}),tracks:(r[1].sources||[]).map(function(x){return{name:x.name,mic:x.id===0}})}})})
    .catch(function(){hkData=false}).then(function(){hkBusy=false;hkRedraw()})}
function hkRedraw(){hkVer++;setKey='';if(hkSt&&page==='reglages')renderSettings(hkSt)}
function hkStop(){if(!hkCap)return;hkCap=null;clearTimeout(hkTimer);api('POST','/v1/hotkeys/capture',{on:0}).catch(function(){});hkRedraw()}
function hkStart(action){
  hkCap={action:action,mods:0};clearTimeout(hkTimer);hkTimer=setTimeout(hkStop,14000);
  api('POST','/v1/hotkeys/capture',{on:1}).catch(function(){});hkRedraw()}
function hkSave(action,mods,vk,name){
  api('POST','/v1/hotkeys',{action:action,mods:mods,vk:vk,key:name}).then(function(k){
    if(hkData)hkData.items=k.items;
    var mine=k.items.filter(function(x){return x.action===action})[0];
    if(mine&&!mine.ok)toast('Another program already uses this key: pick another one');
    hkRedraw()}).catch(function(e){toast('Rejected: '+e.message);hkRedraw()})}
window.addEventListener('keydown',function(e){
  if(!hkCap)return;
  var mods=(e.ctrlKey?2:0)|(e.altKey?1:0)|(e.shiftKey?4:0)|(e.metaKey?8:0),vk=e.keyCode;
  if(vk===9&&!(mods&11)){hkStop();return}
  e.preventDefault();e.stopPropagation();
  if(vk===27){hkSwallow=vk;hkStop();return}
  if((vk>=16&&vk<=18)||vk===91||vk===92||vk===225){if(hkCap.mods!==mods){hkCap.mods=mods;hkRedraw()}return}
  if(e.repeat||!vk||vk===229)return;
  if(e.getModifierState&&e.getModifierState('AltGraph')&&e.key.length===1&&!/[a-z0-9]/i.test(e.key)){toast('AltGr types characters: pick another combination');return}
  var action=hkCap.action,name=hkKeyName(vk,e.key);
  hkSwallow=vk;hkCap=null;clearTimeout(hkTimer);
  hkSave(action,mods,vk,name);
  api('POST','/v1/hotkeys/capture',{on:0}).catch(function(){})},true);
window.addEventListener('keyup',function(e){if(hkSwallow&&e.keyCode===hkSwallow){hkSwallow=0;e.preventDefault();e.stopPropagation()}else if(hkCap){var m=(e.ctrlKey?2:0)|(e.altKey?1:0)|(e.shiftKey?4:0)|(e.metaKey?8:0);if(m!==hkCap.mods){hkCap.mods=m;hkRedraw()}}},true);
window.addEventListener('blur',function(){hkStop()});
function hkRow(action,label,hint,ix){
  var cur=hkData.items.filter(function(x){return x.action===action})[0],on=hkCap&&hkCap.action===action;
  var text=on?(hkCap.mods?hkMods(hkCap.mods)+'…':'Press the keys…'):cur?hkMods(cur.mods)+hkKeyName(cur.vk,cur.key):'Set';
  var b=h('button',{class:'btn hkkey'+(on?' listening':cur?' set':''),type:'button',id:'hk-'+ix,'aria-label':label+': '+(on?'waiting for a key':cur?text:'no shortcut'),text:text});
  b.addEventListener('click',function(){if(on)hkStop();else hkStart(action)});
  var del=h('button',{class:'btn hkdel',type:'button',id:'hk-del-'+ix,'aria-label':'Remove shortcut: '+label,title:'Remove',text:'✕'});
  if(!cur||on){del.disabled=true;del.classList.add('ghost')}
  del.addEventListener('click',function(){hkSave(action,0,0,'')});
  var left=[h('b',{text:label})];if(hint)left.push(h('small',{text:hint}));
  if(cur&&!cur.ok&&!on)left.push(h('small',{class:'hkbad',text:'Another program already uses this key: pick another one.'}));
  return h('div',{class:'hkrow'},[h('div',{class:'hkname'},left),b,del])}
function hkBound(action){return hkData.items.some(function(x){return x.action===action})}
function hkFold(key,title,hint,build,sub){
  var rows=[],count=0;
  build(function(action,label,note){if(hkBound(action))count++;rows.push(hkRow(action,label,note||'',hkN++))},rows);
  var head=[h('b',{text:title})];if(count)head.push(h('span',{class:'hkcount',text:String(count),title:'Shortcuts set'}));
  var kids=[h('summary',{id:'hksum-'+hkS++},head)];if(hint)kids.push(h('p',{class:'hint',text:hint}));
  var d=h('details',{class:sub?'hksub':'panel setp hkcat'},kids.concat(rows));
  if(hkOpen[key])d.open=true;
  d.addEventListener('toggle',function(){hkOpen[key]=d.open});
  d.hkCount=count;return d}
var hkN=0,hkS=0;
function hkPanels(panel){
  if(hkData===null){hkLoad();panel.appendChild(h('p',{class:'hint',text:'Loading…'}));return}
  if(!hkData){panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_KEYS,'Keyboard shortcuts','pink'),h('p',{class:'hint',text:'Shortcuts work with the installed version of Soriq.'})]));return}
  hkN=0;hkS=0;
  panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_KEYS,'Keyboard shortcuts','pink'),h('p',{class:'hint',text:'They work even when your game is in front. A key given to Soriq no longer reaches the game: pick a free one, for example F9 to F11 or the numpad.'})]));
  panel.appendChild(hkFold('micro','Mic','',function(row){HK_MICRO.forEach(function(a){row(a[0],a[1],a[2])})}));
  panel.appendChild(hkFold('fx','Voice and effects','Each key turns it on, then off. For a voice preset, a second press brings back your normal voice.',function(row){HK_FX.forEach(function(a){row(a[0],a[1])})}));
  panel.appendChild(hkFold('hold','While I hold','The voice or effect lasts while the key is held down. Release it and your previous voice comes back.',function(row){HK_HOLD.forEach(function(a){row(a[0],a[1])})}));
  var names=[],mic='';
  hkData.tracks.forEach(function(t){if(names.indexOf(t.name)<0)names.push(t.name);if(t.mic)mic=t.name});
  var here=names.slice();
  hkData.items.forEach(function(x){if(x.action.indexOf('track:')===0){var n=x.action.slice(x.action.indexOf(':',6)+1);if(names.indexOf(n)<0)names.push(n)}});
  var total=0,tracks=names.map(function(name,i){
    var d=hkFold('t:'+name,name,here.indexOf(name)<0?'This track is gone.':'',function(row){
      HK_TRACK.forEach(function(op){var action='track:'+op[0]+':'+name;
        if(!hkBound(action)&&((op[0]==='live'&&!hkData.obs)||(op[0]==='vod'&&!hkData.vod)||((op[0]==='duck'||op[0]==='vod')&&name===mic)||(op[0]==='smute'&&name===mic)||here.indexOf(name)<0))return;
        row(action,op[1])})},true);
    total+=d.hkCount;return d});
  var all=hkFold('tracks','Tracks','Open a track. Volumes move 2 dB per press, and keep going while you hold the key.',function(row,rows){tracks.forEach(function(d){rows.push(d)})});
  if(total)all.firstChild.appendChild(h('span',{class:'hkcount',text:String(total),title:'Shortcuts set'}));
  panel.appendChild(all);
  panel.appendChild(hkFold('out','Outputs','Volumes move 2 dB per press, and keep going while you hold the key.',function(row){HK_OUT.forEach(function(a){if(a[0].indexOf('out:obs_')===0&&!hkData.obs&&!hkBound(a[0]))return;row(a[0],a[1])})}));
  var pads=hkData.pads.slice();hkData.items.forEach(function(x){if(x.action.indexOf('pad:')===0&&pads.indexOf(x.action.slice(4))<0)pads.push(x.action.slice(4))});
  panel.appendChild(hkFold('pads','Soundboard',pads.length?'One press plays the sound, a second one stops it.':'Add sounds on the Soundboard page to give them a key.',function(row){
    row('sounds','Stop sounds','Stops every soundboard sound.');
    pads.forEach(function(name){row('pad:'+name,name,hkData.pads.indexOf(name)<0?'This sound is no longer in the soundboard.':'')})}));
  var profs=hkData.profiles.slice();hkData.items.forEach(function(x){if(x.action.indexOf('profile:')===0&&profs.indexOf(x.action.slice(8))<0)profs.push(x.action.slice(8))});
  panel.appendChild(hkFold('profiles','Profiles',profs.length?'One press loads the profile.':'Save a profile in Settings › Profiles to give it a key.',function(row){
    profs.forEach(function(name){row('profile:'+name,name,hkData.profiles.indexOf(name)<0?'This profile no longer exists.':'')})}));
  panel.appendChild(hkFold('app','App','',function(row){HK_APP.forEach(function(a){row(a[0],a[1],a[2])})}))}
function renderSettings(st){
  var r=st.routing;if(!r)return;
  hkSt=st;
  if(appCfg===null){if(st.app_mode)loadAppCfg();else appCfg=false}
  var key=JSON.stringify([r,appCfg===null?null:appCfg===false?false:cfgVer,setTab,quitAsk,hkVer,prof.ver,profDel]);if(key===setKey)return;setKey=key;
  var focusId=document.activeElement&&document.activeElement.closest&&document.activeElement.closest('#set-body')?document.activeElement.id:'';
  var obsSec=$('sec-obs');$('obs-home').appendChild(obsSec);   /* la fiche OBS vit hors du panneau pour survivre à sa reconstruction */
  var box=$('set-body');box.textContent='';
  var tabs=h('div',{class:'settabs',role:'tablist','aria-label':'Settings sections'});
  SET_TABS.forEach(function(t){var b=h('button',{class:'btn settab',type:'button',role:'tab','aria-selected':setTab===t[0]?'true':'false',id:'settab-'+t[0],text:t[1]});
    b.addEventListener('click',function(){hkStop();hkData=null;setTab=t[0];quitAsk=false;setKey='';renderSettings(st)});
    b.addEventListener('keydown',function(e){var ix=SET_TABS.map(function(x){return x[0]}).indexOf(t[0]);if(e.key==='ArrowRight'||e.key==='ArrowLeft'){var n=SET_TABS[(ix+(e.key==='ArrowRight'?1:SET_TABS.length-1))%SET_TABS.length][0];hkData=null;setTab=n;setKey='';renderSettings(st);$('settab-'+n).focus();e.preventDefault()}});
    tabs.appendChild(b)});
  box.appendChild(tabs);
  var panel=h('div',{class:'setpanel',role:'tabpanel','aria-labelledby':'settab-'+setTab});box.appendChild(panel);
  var live=appCfg&&typeof appCfg==='object';
  if(setTab==='audio'){
    var rs=h('button',{class:'btn pinkout',type:'button',id:'set-rs'},[icon(ICO_REFRESH,22),h('span',{text:'Restart audio'})]);
    rs.addEventListener('click',function(){$('audio-btn').click()});
    var p=h('div',{class:'panel setp'},[sethead(GLYPH.headset,'Audio','pink')]);
    if(live){
      var d={micro:appCfg.micro,casque:appCfg.casque,stream:appCfg.stream,stream2:appCfg.stream2||'',stream3:appCfg.stream3||''};
      var save=h('button',{class:'btn primary',type:'button',id:'set-save',text:'Save and restart'});save.disabled=true;
      function chg(k,v){d[k]=v;save.disabled=(d.micro===appCfg.micro&&d.casque===appCfg.casque&&d.stream===appCfg.stream&&d.stream2===(appCfg.stream2||'')&&d.stream3===(appCfg.stream3||''))}
      p.appendChild(h('div',{class:'flds'},[selectRow('Mic',appCfg.capture,appCfg.micro,function(v){chg('micro',v)},'set-micro'),selectRow('Headphone output',appCfg.render,appCfg.casque,function(v){chg('casque',v)},'set-casque',{group:true}),selectRow('Voice chat output (1st cable)',appCfg.render,appCfg.stream,function(v){chg('stream',v)},'set-stream',{group:true}),selectRow('Stream output (2nd cable, optional)',appCfg.render,appCfg.stream2||'',function(v){chg('stream2',v)},'set-stream2',{empty:'None: stream and voice chat get the same mix',group:true}),selectRow('VOD output without music (3rd cable, optional)',appCfg.render,appCfg.stream3||'',function(v){chg('stream3',v)},'set-stream3',{empty:'None: the VOD is the same as the stream',group:true})]));
      if(!findCable(appCfg.render))p.appendChild(cableHelp(false,function(){renderSettings(st)}));
      else if(!findCable(appCfg.render,[appCfg.stream,appCfg.casque]))p.appendChild(cableHelp(true,function(){renderSettings(st)}));
      if(r.obs_error)p.appendChild(h('p',{class:'hint warn',id:'set-obs-err',text:'The stream output could not be opened: '+r.obs_error+'. Soriq carries on with a single output (voice chat).'}));
      if(r.vod_error)p.appendChild(h('p',{class:'hint warn',id:'set-vod-err',text:'The VOD output could not be opened: '+r.vod_error+'. Stream and voice chat work as usual.'}));
      p.appendChild(h('dl',{class:'flds'},r.obs?[fld('Discord mic (input to pick in Discord)',r.obs_device||r.stream),fld('Read by your streaming software',r.obs_other_end||r.obs)]:[fld('Read by your streaming software',r.obs_device)]));
      save.addEventListener('click',function(){save.disabled=true;saveCfg(d).then(function(){toast('Choice saved in soriq.ini: the engine is restarting');askRestart(true);$('restart-yes').click()}).catch(function(e){save.disabled=false;toast('Rejected: '+e.message)})});
      p.appendChild(h('p',{class:'hint',text:'The change applies when the engine restarts (a few seconds). To keep Discord and your streaming software apart, add a 2nd virtual cable: the 1st as “Voice chat output”, the 2nd as “Stream output”.'}));
      p.appendChild(h('div',{class:'btnrow'},[save,rs]))}
    else{
      p.appendChild(h('dl',{class:'flds'},[fld('Mic',r.mic),fld('Headphone output',r.head),fld('Voice chat output',r.stream)].concat(r.obs?[fld('Stream output',r.obs)]:[]).concat(r.vod?[fld('VOD output',r.vod)]:[]).concat([fld('Read by your streaming software',r.obs?r.obs_other_end:r.obs_device)])));
      p.appendChild(h('p',{class:'hint',text:'Engine started from a console: choices are made with --mic, --head and --stream. With the installer, you set them here.'}));p.appendChild(rs)}
    panel.appendChild(p);}
  else if(setTab==='profiles'){profPanel(panel,st)}
  else if(setTab==='keys'){hkPanels(panel)}
  else if(setTab==='obs'){
    if(r)panel.appendChild(obsSec);else panel.appendChild(h('p',{class:'hint',text:'The engine has not reported its output to your streaming software yet.'}));
  }
  else if(setTab==='decks'){
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_LAYERS,'Decks','violet'),
      h('div',{class:'decks'},[deckRow('Ulanzi D200X','Ulanzi Studio plugin included',true),deckRow('Elgato','coming soon',false),deckRow('Mirabox','coming soon',false)])]))}
  else if(setTab==='start'){
    var p2=h('div',{class:'panel setp'},[sethead(ICO_REFRESH,'Startup','cyan')]);
    if(live){
      p2.appendChild(switchRow('Start Soriq with Windows','When Windows starts, Soriq sits next to the clock, without a window.',!!appCfg.autostart,function(on,b){saveCfg({autostart:on?1:0}).catch(function(e){b.setAttribute('aria-checked',on?'false':'true');toast('Rejected: '+e.message)})},'set-autostart'));
      p2.appendChild(switchRow('Open the window on launch','Otherwise Soriq starts quietly in the notification area.',!!appCfg.auto_open,function(on,b){saveCfg({auto_open:on?1:0}).catch(function(e){b.setAttribute('aria-checked',on?'false':'true');toast('Rejected: '+e.message)})},'set-autoopen'));
      var port=h('input',{type:'number',class:'setnum',id:'set-port',min:'1024',max:'65535',value:String(appCfg.port||''),'aria-label':'Soriq page port'});
      var pbtn=h('button',{class:'btn',type:'button',id:'set-port-save',text:'Save'});
      pbtn.addEventListener('click',function(){saveCfg({port:port.value}).then(function(){toast('Port saved: it applies at the next restart')}).catch(function(e){toast('Rejected: '+e.message)})});
      p2.appendChild(h('div',{class:'swrow'},[h('div',{},[h('b',{text:'Page port'}),h('small',{text:'Change it only if another program uses it (1024 to 65535).'})]),h('div',{class:'btnrow'},[port,pbtn])]))}
    else p2.appendChild(h('p',{class:'hint',text:'These options exist with the installer. In a console, nothing to set here.'}));
    var q=h('div',{class:'quit'});
    if(live){
      if(!quitAsk){var qb=h('button',{class:'btn danger quitbtn',type:'button',id:'set-quit'},[icon(MUTE_ICON,22),h('span',{text:'Quit Soriq'})]);qb.addEventListener('click',function(){quitAsk=true;setKey='';renderSettings(st);$('set-quit-no').focus()});q.appendChild(qb)}
      else{
        var yes=h('button',{class:'btn danger quitbtn',type:'button',id:'set-quit-yes',text:'Yes, quit'}),no=h('button',{class:'btn',type:'button',id:'set-quit-no',text:'Cancel'});
        no.addEventListener('click',function(){quitAsk=false;setKey='';renderSettings(st);$('set-quit').focus()});
        yes.addEventListener('click',function(){yes.disabled=true;restarting=false;api('POST','/v1/engine/quit').then(function(){restarting=true;byeScreen()}).catch(function(e){yes.disabled=false;toast('Couldn’t quit: '+e.message)})});
        q.appendChild(h('p',{class:'hint',text:'No more Soriq sound in headphones, voice chat or stream until you relaunch it. Quit?'}));q.appendChild(h('div',{class:'btnrow'},[yes,no]))}}
    p2.appendChild(q);panel.appendChild(p2)}
  else if(setTab==='look'){
    var z=lookGet('soriq-zoom','1'),sel=h('select',{class:'setsel',id:'set-zoom','aria-label':'Page size'});
    [['0.9','90 %'],['1','100 %'],['1.1','110 %'],['1.25','125 %']].forEach(function(o){var op=h('option',{value:o[0],text:o[1]});if(o[0]===z)op.selected=true;sel.appendChild(op)});
    sel.addEventListener('change',function(){lookSet('soriq-zoom',sel.value);applyLook()});
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_LAYERS,'Appearance','violet'),
      h('div',{class:'swrow'},[h('div',{},[h('b',{text:'Page size'}),h('small',{text:'Make it bigger if you sit far from the screen, smaller to see more strips.'})]),sel]),
      switchRow('Reduce animations','Turns transitions off: useful on a busy PC or if motion bothers you.',lookGet('soriq-calm','0')==='1',function(on){lookSet('soriq-calm',on?'1':'0');applyLook()},'set-calm'),
      h('p',{class:'hint',text:'These two choices stay in this browser (the Soriq window).'})]))}
  else{
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_INFO,'About','cyan'),
      h('dl',{class:'flds'},[fld('Version',live?'Soriq '+appCfg.version:'—'),fld('Page address','127.0.0.1:'+(location.port||'80')),fld('Settings file',live?appCfg.ini_path:'—')]),
      h('p',{class:'hint',text:'Your audio and settings stay on your PC. Soriq goes online for two things: asking GitHub whether a new version exists, and downloading it when you click “Install update”. You can edit the settings file by hand (notification area icon › Open folder).'})]));
    if(live){
      var nb=h('button',{class:'btn',type:'button',id:'set-news',text:'See what’s new'});nb.addEventListener('click',function(){openWhatsNew(appCfg.version,'',true)});
      var cb=h('button',{class:'btn',type:'button',id:'set-check',text:'Check now'}),msg=h('span',{class:'hint',id:'set-checkmsg',role:'status'});
      cb.disabled=appCfg.verif_maj===false;
      cb.addEventListener('click',function(){cb.disabled=true;msg.textContent='Checking…';checkUpdate(false).then(function(r){cb.disabled=false;msg.textContent=r==='none'?'You have the latest version.':r==='error'?'Couldn’t reach GitHub.':'';if(r==='new')openUpdate()})});
      panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_INFO,'Updates','cyan'),
        switchRow('Check for new versions','Soriq asks GitHub when it opens. Your audio and settings are not sent.',appCfg.verif_maj!==false,function(on){
          saveCfg({verif_maj:on?1:0}).then(function(){if(!on){upd=null;$('upd-btn').hidden=true}setKey=''}).catch(function(){setKey=''})},'set-verif'),
        h('div',{class:'btnrow'},[nb,cb,msg])]))}
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_INFO,'Beta version: a problem?','pink'),h('p',{class:'hint',id:'set-beta',text:'There is no official support, but you can contact me on Discord: we’ll look for a solution together. To help me understand, click “Copy report” on the Health page and paste it in your message. Attach the soriq.log file (icon next to the clock › Open folder) and say what you were doing: app, game, streaming software.'})]));
    var gb=[h('button',{class:'btn',type:'button',id:'set-tour',text:'Take the guided tour'})];gb[0].addEventListener('click',function(){startTour()});
    if(live){var wb=h('button',{class:'btn',type:'button',id:'set-wizard',text:'Run the setup wizard again'});wb.addEventListener('click',function(){openWizard()});gb.unshift(wb)}
    panel.appendChild(h('div',{class:'panel setp'},[sethead(ICO_INFO,'Wizard and guided tour','violet'),h('p',{class:'hint',text:'The wizard sets up mic, headphones and voice chat. The tour shows the buttons of the Mixer and the other pages.'}),h('div',{class:'btnrow'},gb)]))}
  if(focusId){var f=$(focusId);if(f&&f.focus)f.focus()}}
function byeScreen(){
  var o=h('div',{class:'bye',role:'alertdialog','aria-modal':'true','aria-labelledby':'bye-t'},[h('h2',{id:'bye-t',text:'Soriq is closed'}),h('p',{text:'The engine is stopped. You can close this window. To start it again, open Soriq from the Start menu.'})]);
  document.body.appendChild(o)}

/* ---- pages (rail à gauche) et bascule de vue ---- */
var view='simple',page='mixeur';
var NSV='http'+':'+'//www.w3.org/2000/svg';
function icon(paths,sz){sz=sz||24;var svg=document.createElementNS(NSV,'svg');['viewBox:0 0 24 24','width:'+sz,'height:'+sz,'fill:none','stroke:currentColor','stroke-width:1.8','stroke-linecap:round','stroke-linejoin:round','focusable:false','aria-hidden:true'].forEach(function(kv){var i=kv.indexOf(':');svg.setAttribute(kv.slice(0,i),kv.slice(i+1))});paths.forEach(function(d){var q=document.createElementNS(NSV,'path');q.setAttribute('d',d);svg.appendChild(q)});return svg}
var STREAM_ICON=[circ(12,12,2),'M7.8 7.8a6 6 0 0 0 0 8.4','M16.2 7.8a6 6 0 0 1 0 8.4','M4.9 4.9a10 10 0 0 0 0 14.2','M19.1 4.9a10 10 0 0 1 0 14.2'];
var PAGES=[
  ['mixeur','Mixer',['M6 4v16','M12 4v16','M18 4v16','M4 9h4','M10 15h4','M16 8h4']],
  ['voix','Voice',GLYPH.mic],
  ['soundboard','Soundboard',GLYPH.pads],
  ['sources','Sources',GLYPH.cable],
  ['sante','Health',GLYPH.wave],
  ['reglages','Settings',['M4 7h10','M18 7h2','M4 17h2','M10 17h10',circ(16,7,2),circ(8,17,2)]]];
var PAGE_NAME={};PAGES.forEach(function(p){PAGE_NAME[p[0]]=p[1]});
(function(){var rail=$('rail');PAGES.forEach(function(p){var b=h('button',{type:'button',class:'rb','data-page':p[0]});b.appendChild(icon(p[2]));b.appendChild(h('span',{text:p[1]}));b.addEventListener('click',function(){showPage(p[0],true)});rail.appendChild(b)})})();
function showPage(p,push){
  if(!PAGE_NAME[p])p='mixeur';page=p;
  if(p==='reglages'){hkData=null;setKey=''}else hkStop();
  $('view-simple').hidden=!(p==='mixeur'&&view==='simple');$('view-adv').hidden=!(p==='mixeur'&&view==='adv');
  PAGES.forEach(function(q){if(q[0]!=='mixeur')$('page-'+q[0]).hidden=p!==q[0]});
  Array.prototype.forEach.call(document.querySelectorAll('.rb'),function(b){if(b.getAttribute('data-page')===p)b.setAttribute('aria-current','page');else b.removeAttribute('aria-current')});
  document.title='Soriq · '+(p==='mixeur'?(view==='adv'?'Advanced view':'Simple view'):PAGE_NAME[p]);
  if(push&&location.hash!=='#'+p){try{history.replaceState(null,'','#'+p)}catch(e){}}
  tick()}
function setView(v,save){
  view=v==='adv'?'adv':'simple';
  $('tab-simple').setAttribute('aria-pressed',view==='simple'?'true':'false');$('tab-adv').setAttribute('aria-pressed',view==='adv'?'true':'false');
  if(save){try{localStorage.setItem('soriq-view',view)}catch(e){}}
  showPage('mixeur',true)}
$('tab-simple').addEventListener('click',function(){setView('simple',true)});
$('tab-adv').addEventListener('click',function(){setView('adv',true)});
window.addEventListener('hashchange',function(){var p=location.hash.replace('#','');if(p!==page)showPage(p,false)});
/* bloc Sorties repliable */
function setDock(shut,save){var d=$('dock');d.classList.toggle('shut',shut);var b=$('dock-toggle');b.setAttribute('aria-expanded',shut?'false':'true');b.setAttribute('aria-label',shut?'Expand the Outputs panel':'Collapse the Outputs panel');if(save){try{localStorage.setItem('soriq-dock',shut?'0':'1')}catch(e){}}}
$('dock-toggle').addEventListener('click',function(){setDock(!$('dock').classList.contains('shut'),true)});
/* menu « Moteur connecté ▾ » : redémarrer l'audio / le moteur */
function engineMenu(open){var m=$('engine-menu'),b=$('engine-btn');m.hidden=!open;b.setAttribute('aria-expanded',open?'true':'false')}
$('engine-btn').addEventListener('click',function(e){e.stopPropagation();engineMenu($('engine-menu').hidden)});
document.addEventListener('click',function(e){if(!$('engine-menu').hidden&&!$('engine-menu').contains(e.target))engineMenu(false)});
document.addEventListener('keydown',function(e){if(e.key==='Escape'&&!$('engine-menu').hidden){engineMenu(false);$('engine-btn').focus()}});

/* ---- redémarrage du moteur audio ---- */
function restartNote(msg,bad){var c=$('conn');connOk=null;c.textContent=msg;c.className='chip'+(bad?' bad':'')}
function restartWait(){
  var t0=Date.now(),wentDown=false;
  (function poll(){
    var el=Date.now()-t0;
    if(el>60000){restarting=false;restartNote('The engine is not coming back: relaunch soriq_engine.exe by hand',true);return}
    fetch('/',{cache:'no-store',credentials:'omit'}).then(function(r){
      if(r.ok&&(wentDown||el>10000)){location.reload();return}
      setTimeout(poll,500)
    }).catch(function(){wentDown=true;setTimeout(poll,500)})})()}
var audioRestarting=false,audioNoteTimer=0;
function audioNote(msg){var n=$('audio-note');clearTimeout(audioNoteTimer);if(!msg){n.hidden=true;n.textContent='';return}n.hidden=false;n.textContent=msg}
function audioFull(msg){audioRestarting=false;restarting=true;$('audio-btn').disabled=true;$('restart-btn').disabled=true;audioNote('');restartNote(msg);restartWait()}
function audioPoll(t0){
  setTimeout(function(){
    var el=Date.now()-t0;
    if(el>25000){audioRestarting=false;$('audio-btn').disabled=false;audioNote('Restarting the audio is taking too long: try “Restart engine”.');return}
    fetch('/v1/audio/restart',{headers:{'X-Soriq-Token':TOKEN},cache:'no-store',credentials:'omit'}).then(function(r){return r.json().then(function(j){return {ok:r.ok,j:j}})}).then(function(x){
      var st=x.ok?x.j.state:'';
      if(st==='running'){audioPoll(t0);return}
      if(st==='failed'){audioFull('Windows refused to reopen the audio: the engine is restarting completely…');return}
      audioRestarting=false;$('audio-btn').disabled=false;
      if(st==='done'){audioNote('Audio restarted in '+(x.j.last_ms/1000).toFixed(1)+' s');audioNoteTimer=setTimeout(function(){audioNote('')},6000)}
      else audioNote('Audio restart: unexpected answer from the engine')
    }).catch(function(){audioFull('The engine stopped answering: full restart in progress…')})
  },250)}
$('audio-btn').addEventListener('click',function(){
  if(audioRestarting||restarting)return;
  audioRestarting=true;$('audio-btn').disabled=true;audioNote('Restarting audio…');
  api('POST','/v1/audio/restart').then(function(){audioPoll(Date.now())}).catch(function(e){audioRestarting=false;$('audio-btn').disabled=false;audioNote('');toast('Couldn’t restart the audio: '+e.message)})});
function askRestart(on){$('restart-btn').hidden=on;$('restart-ask').hidden=!on;if(on)$('restart-no').focus();else $('restart-btn').focus()}
$('restart-btn').addEventListener('click',function(){askRestart(true)});
$('restart-no').addEventListener('click',function(){askRestart(false)});
$('restart-yes').addEventListener('click',function(){
  restarting=false;api('POST','/v1/engine/restart').then(function(){
    restarting=true;askRestart(false);engineMenu(false);$('restart-btn').disabled=true;restartNote('Restarting the engine…');restartWait()
  }).catch(function(e){askRestart(false);toast('Couldn’t restart: '+e.message)})});

/* ---- assistant de premier lancement (micro, casque, stream) et visite guidée ---- */
var wiz=null,tour=null,assistantAsked=false;
function sessGet(k){try{return sessionStorage.getItem(k)}catch(e){return null}}
function sessSet(k,v){try{sessionStorage.setItem(k,v)}catch(e){}}
function trapKeys(panel,onEsc){
  return function(e){
    if(e.key==='Escape'){e.preventDefault();e.stopPropagation();onEsc();return}
    if(e.key!=='Tab')return;
    var f=[].slice.call(panel.querySelectorAll('button:not([disabled]),select:not([disabled]),a[href]'));if(!f.length){e.preventDefault();return}
    var first=f[0],last=f[f.length-1];
    if(!panel.contains(document.activeElement)){e.preventDefault();first.focus()}
    else if(e.shiftKey&&document.activeElement===first){e.preventDefault();last.focus()}
    else if(!e.shiftKey&&document.activeElement===last){e.preventDefault();first.focus()}}}
/* ---- v0.66 : « Quoi de neuf » après une mise à jour, et alerte quand une nouvelle version sort sur GitHub ---- */
var NOTES=[{"v": "0.71", "items": [{"type": "better", "title": "Clearer updates", "text": "A screen shows each step, the window closes, reopens by itself and confirms the update is installed."}, {"type": "fix", "title": "The right window comes to the front", "text": "With a web page about Soriq open, Soriq could bring it forward instead of its own window."}]}, {"v": "0.70", "items": [{"type": "new", "title": "One-click update", "text": "When a new version is out, Soriq can download it, install it and restart with your settings, once you confirm."}, {"type": "new", "title": "Music ducks when you talk", "text": "Turn ducking on in the Outputs panel, pick the tracks and set how much they drop."}, {"type": "new", "title": "Profiles", "text": "One set of settings per kind of stream, loaded with a click or a key. In Settings, Profiles."}, {"type": "new", "title": "Export and share", "text": "A profile or your current settings fit in one file you can send or keep as a backup."}, {"type": "new", "title": "Hold a key for a voice effect", "text": "Voice, reverb or echo for as long as you hold the key. In Settings, Shortcuts."}, {"type": "new", "title": "VOD without music", "text": "A third output, using one more virtual cable, for a replay without the music."}, {"type": "new", "title": "Why can’t they hear me?", "text": "One button listens to your mic for 4 seconds, finds the problem and offers the fix."}]}, {"v": "0.69", "items": [{"type": "new", "title": "Global keyboard shortcuts", "text": "One key is enough, even while your game is in front: push to talk or hold to mute, voice and effects, every track, output volumes, soundboard. Set them in Settings, Shortcuts tab."}, {"type": "new", "title": "Device popups", "text": "A Soriq-coloured message at the bottom right of the screen when a device is unplugged, comes back or appears. Hidden from screen capture."}, {"type": "new", "title": "Automatic reconnection", "text": "Mic or headset unplugged mid-stream? Plug it back in and Soriq picks it up on its own. Everything else keeps running in the meantime. Soriq also starts when it isn’t plugged in yet."}, {"type": "new", "title": "Unplugged device alert", "text": "A banner tells you which device is missing, on every page."}]}, {"v": "0.66", "items": [{"type": "new", "title": "What’s new window", "text": "After each update, Soriq shows you what changed. You can open it again in Settings, About."}, {"type": "new", "title": "New version alert", "text": "When a release is out, Soriq tells you when it opens and gives you the link. You can turn this check off in Settings, About."}]}, {"v": "0.65", "items": [{"type": "new", "title": "Soriq speaks English", "text": "The app, the installer and the tray menu are available in English. The switch at the top right changes the language."}]}];   /* rempli par tools/embed_ui.py à partir de app/notes.json */
var RELEASES_URL='https:'+'//github.com/Mickog91/soriq/releases';
var LATEST_API='https:'+'//api.github.com/repos/Mickog91/soriq/releases/latest';
var news=null,upd=null;
function verNum(v){var m=/^(\d{1,4})\.(\d{1,4})(?:\.(\d{1,4}))?$/.exec(String(v||''));return m?Number(m[1])*1e8+Number(m[2])*1e4+Number(m[3]||0):0}
/* le texte de la release GitHub : sous « ## Nouveautés » (ou « ## What’s new »), des lignes « - **Nouveau · Titre** : explication » */
function parseNotes(body){
  var want=(EN?'What’s new':'What’s new').replace(/’/g,"'"),on=false,out=[];
  String(body||'').split(/\r?\n/).forEach(function(line){
    if(/^##\s/.test(line)){on=line.replace(/^##\s+/,'').replace(/’/g,"'").trim()===want;return}
    var m=on&&/^\s*[-*]\s+(.+)$/.exec(line);if(!m||out.length>=20)return;
    var k=/^\*\*([^·*]+)·([^*]+)\*\*\s*:?\s*(.*)$/.exec(m[1]);
    if(!k){out.push({type:'better',title:m[1].replace(/\*\*/g,'').slice(0,200),text:''});return}
    var tag=k[1].trim().toLowerCase();
    out.push({type:/^(nouveau|new)/.test(tag)?'new':/^(corr|fix)/.test(tag)?'fix':'better',title:k[2].trim().slice(0,200),text:k[3].trim().slice(0,600)})});
  return out}
function newsTag(t){return h('span',{class:'newstag '+t,text:t==='new'?'New':t==='fix'?'Fix':'Improved'})}
function closeNews(){if(!news||news.locked)return;var n=news;news=null;document.removeEventListener('keydown',n.keys,true);n.root.remove();if(n.back&&n.back.focus&&document.contains(n.back))n.back.focus();if(n.onClose)n.onClose()}
function openNews(o){
  if(news||wiz||tour)return false;
  var list=h('div',{class:'newslist',tabindex:'0','aria-label':'List of changes'});
  o.groups.forEach(function(g){
    if(g.head)list.appendChild(h('h3',{class:'newsver',text:g.head}));
    g.items.forEach(function(it){list.appendChild(h('div',{class:'newsitem'},[newsTag(it.type),h('div',{},[h('b',{text:it.title}),it.text?h('span',{class:'txt',text:it.text}):null])]))})});
  var foot=h('div',{class:'newsfoot'});
  if(o.link&&o.install)updateFoot(foot,o,'offer');
  else if(o.link){
    var later=h('button',{class:'btn',type:'button',id:'news-later',text:'Later'});later.addEventListener('click',closeNews);foot.appendChild(later);
    var dl=h('a',{class:'btn news-main',id:'news-dl',href:o.link,target:'_blank',rel:'noopener noreferrer',text:'Download the update'});dl.addEventListener('click',function(){setTimeout(closeNews,0)});foot.appendChild(dl)}
  else{var ok=h('button',{class:'btn news-main',type:'button',id:'news-ok',text:'Got it'});ok.addEventListener('click',closeNews);foot.appendChild(ok)}
  var panel=h('div',{class:'newspanel',role:'dialog','aria-modal':'true','aria-labelledby':'news-title'},[
    h('div',{class:'newshead'+(o.done?' done':'')},[o.done?h('span',{class:'donemark','aria-hidden':'true',text:'✓'}):null,h('p',{class:'kicker',text:o.kicker}),h('h2',{id:'news-title',text:o.title}),h('p',{text:o.sub})]),list,foot]);
  var root=h('div',{class:'newswrap'},[panel]);
  news={root:root,back:document.activeElement,onClose:o.onClose,keys:trapKeys(panel,closeNews)};
  document.body.appendChild(root);
  document.addEventListener('keydown',news.keys,true);
  (foot.querySelector('.news-main')||foot.firstChild).focus();
  return true}
/* mise à jour depuis l'application : proposer, confirmer (le son est coupé), télécharger, installer, puis recharger la page */
function updateFoot(foot,o,step,text){
  foot.textContent='';
  var msg=null;
  function say(t){msg=h('p',{class:'upmsg',id:'up-msg',role:'status',tabindex:'-1',text:t});foot.appendChild(msg)}
  function btn(id,label,main,fn){var b=h('button',{class:'btn'+(main?' news-main':''),type:'button',id:id,text:label});b.addEventListener('click',fn);foot.appendChild(b);return b}
  function link(label){var a=h('a',{class:'btn',id:'news-dl',href:o.link,target:'_blank',rel:'noopener noreferrer',text:label});a.addEventListener('click',function(){setTimeout(closeNews,0)});foot.appendChild(a)}
  if(step==='offer'){btn('news-later','Later',false,closeNews);link('Download page');
    btn('up-go','Install update',true,function(){updateFoot(foot,o,'confirm');$('up-no').focus()})}
  else if(step==='confirm'){say('Soriq’s audio stops while it installs. The window closes and reopens by itself. If you are live, wait until you’re done.');
    btn('up-no','Cancel',false,function(){updateFoot(foot,o,'offer');$('up-go').focus()});
    btn('up-yes','Yes, install',true,function(){runUpdate(foot,o)})}
  else if(step==='failed'){say(text);btn('news-later','Close',false,closeNews);link('Download page');
    btn('up-retry','Try again',true,function(){runUpdate(foot,o)}).focus()}
  else{say(text);btn('news-later','Close',false,closeNews).focus()}}
/* écran plein pendant la mise à jour : les trois étapes, toujours en mouvement, pour qu'on ne croie pas que c'est figé */
function updateScreen(version){
  var steps=['Download','Install','Restart'].map(function(t){var st=h('span',{class:'upst'});return {li:h('li',{},[h('i',{'aria-hidden':'true'}),h('span',{text:t}),st]),st:st}});
  var bar=h('progress',{class:'upbar',id:'up-bar',max:'100','aria-label':'Update progress'});
  var msg=h('p',{class:'upmsg',id:'up-msg',role:'status'});
  var wait=h('div',{class:'upwait','aria-hidden':'true'},[h('i'),h('i'),h('i'),h('i'),h('i')]);
  var box=h('div',{class:'upbox',tabindex:'-1',role:'dialog','aria-modal':'true','aria-labelledby':'up-title'},[wait,
    h('h2',{id:'up-title',text:'Updating Soriq to '+version}),h('ol',{class:'upsteps'},steps.map(function(x){return x.li})),bar,msg,
    h('p',{class:'uphint',text:'The window will close and reopen by itself. You don’t need to do anything.'})]);
  var root=h('div',{class:'upscreen',id:'up-screen'},[box]);document.body.appendChild(root);box.focus();
  return {root:root,bar:bar,
    step:function(n,text){steps.forEach(function(x,i){x.li.className=i<n?'done':i===n?'now':'';x.st.textContent=i<n?'done':i===n?'active':''});msg.textContent=text},
    close:function(){root.remove()}}}
function reloadUpdated(){var q=location.search.replace(/[?&](maj|tray)=1/g,'').replace(/^&/,'?');location.replace(location.pathname+(q?q+'&':'?')+'maj=1')}
function runUpdate(foot,o){
  if(!news)return;
  news.locked=true;foot.textContent='';   /* aucun bouton ne reste atteignable derrière l’écran de mise à jour */
  var sc=updateScreen(o.version),last=0,misses=0;
  sc.step(0,'Soriq is downloading the new version…');sc.bar.value=0;
  function fail(t){sc.close();if(!news)return;news.locked=false;updateFoot(foot,o,'failed',t)}
  function install(){sc.step(1,'Installing… Soriq’s audio is off for a moment.');sc.bar.removeAttribute('value');restarting=true;restartNote('Updating…');updateWait(sc,fail,foot,o)}
  function poll(){api('GET','/v1/app/update').then(function(s){
    misses=0;
    if(s.state==='download'){last=s.percent;sc.bar.value=s.percent;sc.step(0,'Downloading… '+s.percent+' %');setTimeout(poll,400)}
    else if(s.state==='install')install();
    else fail(s.message||'The update did not complete.')
  }).catch(function(){
    if(++misses<6){setTimeout(poll,500);return}
    if(last===100)install();else fail('The engine stopped answering. Restart Soriq, then try again.')})}
  api('POST','/v1/app/update',{v:o.version}).then(poll).catch(function(e){fail(e.message)})}
/* Soriq s'arrête, l'installeur passe, le nouveau Soriq ferme cette fenêtre et en ouvre une neuve. S'il ne la ferme pas
   (page ouverte dans un navigateur ordinaire), elle se recharge d'elle-même au bout de quelques secondes. */
function updateWait(sc,fail,foot,o){
  var t0=Date.now(),back=0;
  (function poll(){
    if(Date.now()-t0>90000){restarting=false;sc.close();if(news){news.locked=false;updateFoot(foot,o,'lost','Soriq is not coming back. Open it from the desktop shortcut or the Start menu.')}return}
    fetch('/v1/app/update',{headers:{'X-Soriq-Token':TOKEN},cache:'no-store',credentials:'omit'}).then(function(r){
      if(r.status===401){   /* nouveau jeton : le Soriq mis à jour a pris la place */
        if(!back){back=Date.now();sc.step(2,'Soriq is restarting…')}
        if(Date.now()-back>8000)reloadUpdated();else setTimeout(poll,500);return}
      return r.json().then(function(s){
        if(s.state==='failed'){restarting=false;fail(s.message)}
        else if(s.state==='idle')reloadUpdated();
        else setTimeout(poll,500)})
    }).catch(function(){sc.step(2,'Soriq is restarting…');setTimeout(poll,500)})})()}
/* les nouveautés de la version installée. since vide : seulement la version actuelle ; all : tout l’historique (bouton des Réglages) */
function openWhatsNew(cur,since,all,onClose){
  var vs=NOTES.filter(function(n){return verNum(n.v)<=verNum(cur)&&(all||(since?verNum(n.v)>verNum(since):n.v===cur))});
  if(!vs.length)return false;
  return openNews({kicker:'What’s new',title:'Soriq '+cur,sub:all?'Changes, version by version.':'Soriq has just been updated. Here’s what changed.',
    groups:vs.map(function(n){return {head:vs.length>1?'Version '+n.v:'',items:n.items}}),onClose:onClose})}
/* première fenêtre après « Installer la mise à jour » : dire clairement que c'est fait */
function openUpdated(cur,seen){
  var vs=NOTES.filter(function(n){return verNum(n.v)<=verNum(cur)&&(verNum(seen)&&verNum(seen)<verNum(cur)?verNum(n.v)>verNum(seen):n.v===cur)});
  try{history.replaceState(null,'',location.pathname+location.search.replace(/[?&]maj=1/,'')+location.hash)}catch(e){}   /* F5 ne le redit pas */
  return openNews({kicker:'Update complete',done:true,title:'Soriq '+cur+' is installed',sub:'Everything went fine and your settings are kept.',
    groups:vs.map(function(n){return {head:vs.length>1?'Version '+n.v:'',items:n.items}}),
    onClose:function(){saveCfg({notes_vues:cur,maj_vue:cur}).then(function(){setKey=''}).catch(function(){})}})}
function openUpdate(){
  if(!upd||!appCfg)return;
  openNews({kicker:'New version',title:'Soriq '+upd.v+' is available',sub:'You have version '+appCfg.version+'. The installer keeps your settings.',
    link:RELEASES_URL+'/tag/v'+upd.v,install:appCfg.maj_auto===true,version:upd.v,
    groups:[{head:'',items:upd.items.length?upd.items:[{type:'better',title:'Details on the download page',text:''}]}],
    onClose:function(){saveCfg({maj_vue:upd.v}).then(function(){setKey=''}).catch(function(){})}})}
/* demande à GitHub la dernière version publiée. auto : ouvre la fenêtre si cette version n’a pas encore été montrée */
function checkUpdate(auto){
  if(!appCfg||appCfg.verif_maj===false)return Promise.resolve('off');
  return fetch(LATEST_API,{cache:'no-store',credentials:'omit',referrerPolicy:'no-referrer'}).then(function(r){if(!r.ok)throw new Error('HTTP '+r.status);return r.json()}).then(function(j){
    if(!appCfg||appCfg.verif_maj===false)return 'off';
    var v=String(j.tag_name||'').replace(/^v/,'');
    if(!(verNum(v)>verNum(appCfg.version))){upd=null;$('upd-btn').hidden=true;return 'none'}
    upd={v:v,items:parseNotes(j.body)};
    var b=$('upd-btn');b.hidden=false;b.textContent='Update '+v;
    if(auto&&appCfg.maj_vue!==v)openUpdate();
    return 'new'}).catch(function(){return 'error'})}   /* pas d’Internet ou GitHub injoignable : on ne dit rien */
function newsAtStart(c){
  var cur=c.version,seen=c.notes_vues||'';
  if(!verNum(cur))return;
  setInterval(function(){checkUpdate(false)},6*3600*1000);   /* en cours de live : seulement le bouton en haut, jamais de fenêtre */
  if(/[?&]maj=1/.test(location.search)&&openUpdated(cur,seen))return;
  if(verNum(seen)<verNum(cur)){
    var done=function(){saveCfg({notes_vues:cur}).catch(function(){}).then(function(){checkUpdate(true)})};
    if(openWhatsNew(cur,seen,false,done))return;
    done();return}
  checkUpdate(true)}
$('upd-btn').addEventListener('click',openUpdate);
function maybeAssistant(st){
  if(assistantAsked||!st.app_mode||wiz||tour)return;
  assistantAsked=true;
  api('GET','/v1/app/config').then(function(c){appCfg=c;cfgVer++;setKey='';
    if(c.assistant_fait===false){if(verNum(c.version))saveCfg({notes_vues:c.version}).catch(function(){});openWizard()}   /* nouvelle installation : rien à annoncer */
    else if(sessGet('soriq-tour')==='1'){sessSet('soriq-tour','0');startTour()}
    else newsAtStart(c)}).catch(function(){})}
function closeWiz(){if(!wiz)return;document.removeEventListener('keydown',wiz.keys,true);wiz.root.remove();wiz=null}
var WIZ_N=6;
var CABLE_URL='https:'+'//vb-audio.com/Cable/';   /* simple lien que la personne ouvre : aucune ressource n'est chargée par la page */
var isCableName=function(n){return /(cable|câble)([- ]?[a-d])? input|virtual cable/i.test(n||'')};
function findCable(list,skip){var r='';(list||[]).forEach(function(n){if(!r&&isCableName(n)&&(!skip||skip.indexOf(n)<0))r=n});return r}
function outName(n){return String(n||'').replace(/\binput\b/i,'Output').replace(/\s*\(.*\)\s*$/,'')}
/* encart « pas de câble virtuel » : lien de téléchargement + relecture de la liste Windows */
function cableHelp(second,onRefresh){
  var a=h('a',{class:'btn pinkout',href:CABLE_URL,target:'_blank',rel:'noopener noreferrer',id:'cable-dl',text:'Download a virtual cable (free)'});
  var rf=h('button',{class:'btn',type:'button',id:'cable-refresh',text:'Refresh list'});
  rf.addEventListener('click',function(){rf.disabled=true;api('GET','/v1/app/config').then(function(c){appCfg=c;cfgVer++;setKey=''}).catch(function(){}).then(function(){rf.disabled=false;onRefresh()})});
  return h('div',{class:'cablehelp',role:'status'},[
    h('b',{text:second?'A 2nd virtual cable is needed':'No virtual cable detected'}),
    h('p',{text:second?'To set up your streaming software separately, you need a 2nd cable. It installs like the first one (the 2-cable pack is on the same page).':'A virtual cable sends Soriq to Discord and your streaming software, without going through your headphones. It is free and installs in a minute.'}),
    h('p',{class:'hint',text:'Once installed, restart Windows, then click “Refresh list”.'}),
    h('div',{class:'btnrow'},[a,rf])])}
function openWizard(){
  if(wiz||tour||!appCfg||typeof appCfg!=='object')return;
  var d={micro:appCfg.micro,casque:appCfg.casque,stream:appCfg.stream,stream2:appCfg.stream2||''},step=0,touched={stream:false};
  var isCable=isCableName;
  var panel=h('div',{class:'pickpanel wizpanel',role:'dialog','aria-modal':'true','aria-labelledby':'wiz-title'}),root=h('div',{class:'pickwrap wizwrap'},[panel]);
  document.body.appendChild(root);
  var meterFill=null,meterTxt=null;
  function changed(){return d.micro!==appCfg.micro||d.casque!==appCfg.casque||d.stream!==appCfg.stream||d.stream2!==(appCfg.stream2||'')}
  function finish(withTour,btn){
    if(btn)btn.disabled=true;
    var q={assistant_fait:1};if(changed()){q.micro=d.micro;q.casque=d.casque;q.stream=d.stream;q.stream2=d.stream2}
    saveCfg(q).then(function(){
      if(withTour)sessSet('soriq-tour','1');
      closeWiz();
      if(changed()){toast('Choice saved: the engine is restarting');askRestart(true);$('restart-yes').click()}
      else if(withTour)startTour()
    }).catch(function(e){if(btn)btn.disabled=false;var m=panel.querySelector('.wizerr');if(m)m.textContent='Couldn’t save: '+e.message})}
  function skip(){saveCfg({assistant_fait:1}).catch(function(){});closeWiz()}
  function pickRow(label,list,cur,key,id,opt){
    return selectRow(label,list,cur,function(v){d[key]=v;if(key==='stream')touched.stream=true;draw(true)},id,opt||{group:key!=='micro'})}
  function card(ic,t,x){return h('div',{class:'wizcard'},[icon(ic,34),h('b',{text:t}),h('small',{text:x})])}
  function draw(keepFocus){
    var fid=keepFocus&&document.activeElement?document.activeElement.id:'';
    panel.textContent='';meterFill=null;meterTxt=null;
    var cableName=findCable(appCfg.render);
    var title,body=[];
    if(step===0){title='Welcome to Soriq';
      body.push(h('p',{class:'wiztxt',text:'Soriq mixes all your sounds and sends each one where it belongs, separately.'}));
      body.push(h('div',{class:'wizcards'},[card(GLYPH.mic,'Your mic','what you say'),card(GLYPH.headset,'Your headphones','what you hear'),card(STREAM_ICON,'Your voice chat','what Discord and your stream hear')]));
      body.push(h('p',{class:'hint',text:'A few quick choices, then a one-minute tour. Everything can be changed later in Settings.'}))}
    else if(step===1){title='Your mic';
      body.push(h('p',{class:'wiztxt',text:'Which mic do you use?'}));
      body.push(pickRow('Mic',appCfg.capture,d.micro,'micro','wiz-micro',{}));
      var same=d.micro===appCfg.micro;
      meterFill=h('i');meterTxt=h('span',{class:'wizsub',text:same?'Talk: the bar should move.':'This mic will be heard once saved: the bar moves in the Mixer.'});
      body.push(h('div',{class:'wizmeter'},[h('div',{class:'hm','aria-hidden':'true'},[meterFill]),meterTxt]));
      if(same)body.push(h('p',{class:'hint',text:'The bar stays still? Try another mic.'}))}
    else if(step===2){title='Your headphones';
      body.push(h('p',{class:'wiztxt',text:'Where do you listen? Your headphones or your speakers.'}));
      body.push(pickRow('Headphone output',appCfg.render,d.casque,'casque','wiz-casque'));
      if(isCable(d.casque))body.push(h('p',{class:'wizwarn',role:'status',text:'“'+d.casque+'” is a virtual cable: you would hear nothing. Pick your headphones or your speakers.'}));
      else body.push(h('p',{class:'hint',text:'The right line is often already selected.'}))}
    else if(step===3){title='Your voice chat';
      if(!touched.stream&&cableName&&d.stream===d.casque){d.stream=cableName;touched.stream=true}
      body.push(h('p',{class:'wiztxt',text:'Discord and your streaming software read this output: a virtual cable, so they don’t hear your headphones.'}));
      body.push(pickRow('Voice chat output',appCfg.render,d.stream,'stream','wiz-stream'));
      if(!cableName)body.push(cableHelp(false,function(){draw()}));
      if(d.stream===d.casque)body.push(h('p',{class:'wizwarn',role:'status',text:'Headphones and voice chat are on the same output: Discord and your streaming software would hear your headphones. Pick a virtual cable.'}));
      else if(isCable(d.stream))body.push(h('p',{class:'wizok',role:'status',text:'Perfect. In Discord, choose “'+outName(d.stream)+'” as your mic. In your streaming software, add an audio input capture on “'+outName(d.stream)+'”.'}));
      else if(cableName)body.push(h('p',{class:'hint',text:'The easiest: a virtual cable (“'+outName(cableName)+'” on the Discord side and on the streaming software side).'}))}
    else if(step===4){title='Your stream (optional)';
      if(d.stream2===d.casque||d.stream2===d.stream)d.stream2='';
      var avail=appCfg.render.filter(function(n){return n!==d.casque&&n!==d.stream});
      body.push(h('p',{class:'wiztxt',text:'Your streaming software can read a separate output: you set up your stream without touching Discord. Without it, both get the same mix.'}));
      body.push(pickRow('Stream output',avail,d.stream2,'stream2','wiz-stream2',{group:true,empty:'No separate output'}));
      if(!findCable(avail))body.push(cableHelp(!!cableName,function(){draw()}));
      else if(d.stream2)body.push(h('p',{class:'wizok',role:'status',text:'In your streaming software, add an audio input capture on “'+outName(d.stream2)+'”.'}));
      else body.push(h('p',{class:'hint',text:'You can skip this step and add it later in Settings.'}))}
    else{title='All set';
      body.push(h('dl',{class:'flds wizsum'},[fld('Mic',d.micro),fld('Headphones',d.casque),fld('Voice chat',d.stream),fld('Stream',d.stream2||'No separate output')]));
      body.push(h('p',{class:'wiztxt',text:changed()?'Soriq will restart its engine (a few seconds) to apply these choices.':'Nothing to change: Soriq already uses these choices.'}));
      body.push(h('p',{class:'hint',id:'wiz-obs-tip',text:'In your streaming software, turn off the automatic desktop audio and mic capture (in OBS: Settings → Audio, set “Desktop Audio” and “Mic/Auxiliary Audio” to Disabled): otherwise you hear yourself twice, and your mic goes through without the effects.'}));
      body.push(h('p',{class:'wizerr',role:'alert'}))}
    var foot=h('div',{class:'pickfoot wizfoot'});
    var sk=h('button',{class:'btn',type:'button',id:'wiz-skip',text:'Skip the wizard'});sk.addEventListener('click',skip);foot.appendChild(sk);
    if(step>0){var bk=h('button',{class:'btn',type:'button',id:'wiz-back',text:'Back'});bk.addEventListener('click',function(){step--;draw()});foot.appendChild(bk)}
    if(step<WIZ_N-1){var nx=h('button',{class:'btn primary',type:'button',id:'wiz-next',text:step===0?'Let’s go':'Next'});nx.addEventListener('click',function(){step++;draw()});foot.appendChild(nx)}
    else{
      var nt=h('button',{class:'btn',type:'button',id:'wiz-done',text:'Save without the tour'});nt.addEventListener('click',function(){finish(false,nt)});
      var yt=h('button',{class:'btn primary',type:'button',id:'wiz-tour',text:'Save and start the tour'});yt.addEventListener('click',function(){finish(true,yt)});
      foot.appendChild(nt);foot.appendChild(yt)}
    panel.appendChild(h('p',{class:'wizstep',text:'Step '+(step+1)+' of '+WIZ_N}));
    panel.appendChild(h('h2',{id:'wiz-title',text:title}));body.forEach(function(b){panel.appendChild(b)});panel.appendChild(foot);
    var f=fid&&document.getElementById(fid);
    if(f&&f.focus)f.focus();else{var t=panel.querySelector('select')||panel.querySelector('.btn.primary');if(t)t.focus()}}
  wiz={root:root,keys:trapKeys(panel,skip),update:function(st){
    if(!meterFill)return;var s=st.sources&&st.sources[0];if(!s||d.micro!==appCfg.micro)return;
    var db=srcDb(s),f=Math.max(0,Math.min(1,(db+60)/60));meterFill.style.width=((1-f)*100).toFixed(0)+'%'}};
  document.addEventListener('keydown',wiz.keys,true);
  draw()}

var TOURCFG=null;
function tourSteps(){
  var first=function(q){return function(){var c=$('sources').querySelector('.card');return c&&(q?c.querySelector(q):c)}};
  var fcol=function(lab){return function(){var c=$('sources').querySelector('.card');if(!c)return null;var ls=c.querySelectorAll('.lab');for(var i=0;i<ls.length;i++)if(ls[i].textContent===lab)return ls[i].parentNode;return null}};
  var rail=function(p){return function(){return document.querySelector('.rb[data-page="'+p+'"]')}};
  var vis=function(e){if(!e||!e.getBoundingClientRect)return null;var r=e.getBoundingClientRect();return r.width>2&&r.height>2?e:null};
  return [
    {page:'mixeur',el:first(),t:'One card per source',x:'One card per sound: mic, Spotify, game, Discord… Your tracks are kept: at the next launch, everything is there.'},
    {page:'mixeur',el:fcol('Headphones'),t:'Headphones',x:'This source’s volume in your headphones. Nothing else moves.'},
    {page:'mixeur',el:fcol('Voice chat'),t:'Voice chat',x:'What goes to Discord and your stream. Independent from the headphones: turn the music down for you without turning it down for them.'},
    {page:'mixeur',el:first('.mutes'),t:'Mute',x:'Mutes the source in headphones, voice chat, or both, without touching the sliders.'},
    {page:'mixeur',el:function(){return document.querySelector('.addtile')},t:'Add a source',x:'A game, Spotify, another mic: click, pick, done.'},
    {page:'mixeur',el:function(){return $('dock')},t:'Outputs',x:'The level of each output: headphones, voice chat and stream. “Mute all” is the panic button; the limiter protects your ears and your audience.'},
    {page:'mixeur',opt:true,el:function(){return vis(document.querySelector('.hbcard'))},t:'Headphone boost',x:'Bass and loudness, only in your headphones. It replaces the Windows enhancements.'},
    {page:'mixeur',view:'adv',el:function(){return vis(document.querySelector('#adv-strips .strip'))||$('tab-adv')},t:'Advanced view',x:'One strip per source, with its equalizer and presets (bass, brighter voice, game…). Simple view is enough to stream.'},
    {page:'voix',el:rail('voix'),t:'Voice',x:'Noise gate, clear voice, reverb, echo, VST3 plugins: everything that transforms your mic.'},
    {page:'soundboard',el:rail('soundboard'),t:'Soundboard',x:'Sounds to fire with one click or from your deck, to headphones, voice chat or stream.'},
    {page:'sources',el:function(){return vis($('auto-box'))||vis(document.querySelector('#page-sources .modes'))||rail('sources')()},t:'Sources',x:'Detected apps, games and devices. Auto-add brings in apps that play sound; closed tracks wait and come back with their settings.'},
    {page:'sante',el:rail('sante'),t:'Health',x:'Crackling or delay? Look here: latency and engine status.'},
    {page:'reglages',el:rail('reglages'),t:'Settings',x:'Mic, headphones, voice chat, stream, streaming software. When Windows starts, Soriq sits next to the clock, without a window. The wizard and the tour are in “About”.'},
    {page:'mixeur',el:null,t:'That’s it!',x:'You’re ready to stream. A problem? The Health page and Settings are there to help.'}]}
function endTour(){
  if(!tour)return;document.removeEventListener('keydown',tour.keys,true);window.removeEventListener('resize',tour.place);window.removeEventListener('scroll',tour.place,true);
  tour.root.remove();var v=tour.view,back=tour.back;tour=null;
  setView(v,false);showPage('mixeur',true);
  if(back&&document.body.contains(back))back.focus()}
function startTour(){
  if(tour||wiz)return;
  var steps=tourSteps().filter(function(s){return !s.opt||(document.querySelector('.hbcard')&&!$('dock').classList.contains('shut'))}),i=0,origView=view;
  var hole=h('div',{class:'tourhole','aria-hidden':'true'}),pop=h('div',{class:'tourpop',role:'dialog','aria-modal':'true','aria-labelledby':'tour-title','aria-describedby':'tour-text'});
  var root=h('div',{class:'tourwrap'},[hole,pop]);document.body.appendChild(root);
  var back=document.activeElement;
  function place(){
    var s=steps[i],el=s.el&&s.el();
    var vw=window.innerWidth,vh=window.innerHeight,small=vw<=640;
    pop.classList.toggle('sheet',small);root.classList.toggle('dim',!el);
    if(el&&el.getBoundingClientRect){
      var r=el.getBoundingClientRect();
      if(r.width<2||r.height<2){el=null}else{
        var pad=6,hl=Math.max(0,r.left-pad),ht=Math.max(0,r.top-pad),hw=Math.min(vw-hl,r.width+pad*2),hh=Math.min(vh-ht,r.height+pad*2);
        hole.style.display='block';hole.style.left=hl+'px';hole.style.top=ht+'px';hole.style.width=hw+'px';hole.style.height=hh+'px';
        if(small){pop.style.left='';pop.style.top='';return}
        var pw=pop.offsetWidth,ph=pop.offsetHeight,g=16,x,y;
        if(hl+hw+g+pw<=vw){x=hl+hw+g;y=ht}
        else if(hl-g-pw>=0){x=hl-g-pw;y=ht}
        else if(ht+hh+g+ph<=vh){x=hl;y=ht+hh+g}
        else if(ht-g-ph>=0){x=hl;y=ht-g-ph}
        else{x=Math.max(8,(vw-pw)/2);y=Math.max(8,vh-ph-12)}
        x=Math.max(8,Math.min(vw-pw-8,x));y=Math.max(8,Math.min(vh-ph-8,y));
        pop.style.left=x+'px';pop.style.top=y+'px';return}}
    hole.style.display='none';
    if(small){pop.style.left='';pop.style.top=''}
    else{pop.style.left=Math.max(8,(vw-pop.offsetWidth)/2)+'px';pop.style.top=Math.max(8,(vh-pop.offsetHeight)/2)+'px'}}
  function show(){
    var s=steps[i];
    if(s.page==='mixeur'){var wv=s.view||'simple';if(view!==wv)setView(wv,false);else showPage('mixeur',false)}else showPage(s.page,false);
    pop.textContent='';
    var nxt=h('button',{class:'btn primary',type:'button',id:'tour-next',text:i===steps.length-1?'Finish':'Next'}),prv=h('button',{class:'btn',type:'button',id:'tour-prev',text:'Previous'}),qt=h('button',{class:'btn',type:'button',id:'tour-quit',text:'Quit the tour'});
    nxt.addEventListener('click',function(){if(i>=steps.length-1)endTour();else{i++;show()}});
    prv.addEventListener('click',function(){if(i>0){i--;show()}});qt.addEventListener('click',endTour);
    pop.appendChild(h('p',{class:'wizstep',text:'Guided tour · '+(i+1)+' of '+steps.length}));
    pop.appendChild(h('h2',{id:'tour-title',text:s.t}));pop.appendChild(h('p',{id:'tour-text',class:'wiztxt',text:s.x}));
    var foot=h('div',{class:'pickfoot wizfoot'});if(i<steps.length-1)foot.appendChild(qt);if(i>0)foot.appendChild(prv);foot.appendChild(nxt);pop.appendChild(foot);
    setTimeout(function(){if(!tour)return;var el=s.el&&s.el();if(el&&el.scrollIntoView)el.scrollIntoView({block:'center',inline:'center'});
      setTimeout(function(){if(!tour)return;place();nxt.focus()},50)},60)}
  tour={root:root,view:origView,back:back,place:place,keys:trapKeys(pop,endTour)};
  document.addEventListener('keydown',tour.keys,true);window.addEventListener('resize',place);window.addEventListener('scroll',place,true);
  show()}

/* ---- boucle ---- */
var busy=false,wake=0;
/* ---- périphérique débranché : le moteur le signale (« lost » dans l'état) et le reprend seul ---- */
var lostKey='',lostSeen={};
function lostLine(l){
  if(l.stuck)return [l.name,' is back, but Windows won’t reopen it. Close the app that is using it, Soriq keeps trying.'];
  var title=l.role==='mic'?'Mic unplugged':l.role==='head'?'Headset unplugged':l.role==='stream'?'Voice output not found':l.role==='obs'?'Live output not found':'Input unplugged';
  var help=l.role==='stream'||l.role==='obs'?'Soriq picks it up as soon as it is back, everything else keeps running.':'Plug it back in, Soriq picks it up on its own. Everything else keeps running, and you can pick another one in Settings.';
  return [title,l.name+'. '+help]}
function renderLost(list){
  list=list||[];var now={};list.forEach(function(l){now[l.role+'|'+l.name]=l.name});
  Object.keys(lostSeen).forEach(function(k){if(!(k in now))toast(lostSeen[k]+': reconnected',true)});lostSeen=now;
  var key=list.map(function(l){return l.role+'|'+l.name+'|'+(l.stuck?1:0)}).join('\n');
  if(key===lostKey)return;lostKey=key;var box=$('lostbar');box.textContent='';box.hidden=!list.length;
  list.forEach(function(l){var x=lostLine(l);box.appendChild(h('p',{},[h('b',{text:x[0]}),document.createTextNode((l.stuck?'':': ')+x[1])]))})}
var navSeen=0;
function goNav(n){if(!n||n.id===navSeen)return;navSeen=n.id;if(n.ms<15000){setTab='audio';setKey='';showPage('reglages',true)}}   /* clic sur un popup « nouveau périphérique » */
function tick(){
  if(busy||restarting)return;busy=true;var t0=Date.now();
  api('GET','/v1/state').then(function(st){setConn(true);renderLost(st.lost);goNav(st.nav);OBS_ON=!!(st.master&&st.master.obs_on);VOD_ON=!!(st.master&&st.master.vod_on);if(t0>=autoStamp)renderAuto(st.auto_add);if(t0>=waitStamp){renderWaiting(st.waiting)}if(t0>=vstStamp)renderVst(st.vst||null,false);renderObs(st);renderSettings(st);renderVoice(st);renderOut(st);if(wiz)wiz.update(st);maybeAssistant(st);if(page==='sources')renderActive(st.sources);if(view==='adv')renderAdv(st);else renderSources(st.sources)}).catch(function(e){if(String(e.message)!=='401')setConn(false)}).then(function(){busy=false});}
function refreshNow(){tick()}
$('why-btn2').addEventListener('click',openDiag);
loadProfiles();setInterval(loadProfiles,1500);
var padBusy=false;
function refreshPads(force){if(padBusy&&!force)return;padBusy=true;api('GET','/v1/pads').then(function(r){renderPads(r)}).catch(function(){}).then(function(){padBusy=false})}
setInterval(tick,100);
(function loop(){refreshPads();setTimeout(loop,anyPlaying||Object.keys(padsPlaying).length?150:500)})();
/* icône de l'onglet / de la fenêtre : le même symbole que l'en-tête, sur fond sombre (fabriquée ici : la CSP interdit toute ressource externe) */
(function(){try{var lg=document.querySelector('.logo svg');if(!lg)return;var c=lg.cloneNode(true);c.setAttribute('viewBox','0 0 256 256');c.setAttribute('width','64');c.setAttribute('height','64');c.removeAttribute('aria-hidden');
  var bg=document.createElementNS(c.namespaceURI,'rect');bg.setAttribute('width','256');bg.setAttribute('height','256');bg.setAttribute('rx','56');bg.setAttribute('fill','#0B0B14');c.insertBefore(bg,c.firstChild);
  var l=document.createElement('link');l.rel='icon';l.type='image/svg+xml';l.href='data:image/svg+xml;charset=utf-8,'+encodeURIComponent(new XMLSerializer().serializeToString(c));document.head.appendChild(l)}catch(e){}})();
var saved=null,dockSaved=null;try{saved=localStorage.getItem('soriq-view');dockSaved=localStorage.getItem('soriq-dock')}catch(e){}
padSetup();applyLook();loadCandidates();
if(dockSaved==='0')setDock(true,false);
if(saved==='adv'){view='adv';$('tab-simple').setAttribute('aria-pressed','false');$('tab-adv').setAttribute('aria-pressed','true')}
showPage(location.hash.replace('#','')||'mixeur',false);
})();
/* écran d'ouverture : une fois par fenêtre, jamais dans un navigateur piloté (tests), clic ou touche pour passer */
(function(){
  var sp=document.getElementById('splash');if(!sp)return;
  var force=/[?&]splash=1/.test(location.search),seen=false;
  var inApp=/[?&]app=1/.test(location.search),fromTray=/[?&]tray=1/.test(location.search);   /* inApp : la fenêtre Soriq ouverte par le programme ; fromTray : ouverte depuis l'icône près de l'horloge */
  function maxi(){if(!inApp)return;try{var tk=document.querySelector('meta[name="soriq-token"]');fetch('/v1/window/maximize',{method:'POST',headers:{'X-Soriq-Token':tk?tk.content:''},cache:'no-store',credentials:'omit'}).catch(function(){})}catch(e){}}
  if(fromTray&&!force){sp.remove();maxi();return}   /* depuis l'icône : pas d'animation, la fenêtre s'ouvre directement en grand */
  try{seen=sessionStorage.getItem('soriq-splash')==='1'}catch(e){}
  if((navigator.webdriver&&!force)||(seen&&!force)){sp.remove();return}
  try{sessionStorage.setItem('soriq-splash','1')}catch(e){}
  var done=false;
  function end(){if(done)return;done=true;sp.classList.add('out');setTimeout(function(){sp.remove()},450);maxi()}
  sp.addEventListener('click',end);document.addEventListener('keydown',end,{once:true});
  var reduced=window.matchMedia&&matchMedia('(prefers-reduced-motion: reduce)').matches;
  setTimeout(end,reduced?900:2900);
})();
</script>
</body>
</html>
)SORIQUI";
static const char* const kCspEn = "default-src 'none'; script-src 'sha256-xqZpz5bXoffpaZJ9NIQ2F1VqD00mh773kjJV1pQnO4c='; style-src 'sha256-peqEG6KNYjbgYXXSEGmRw/U5WpCqSEP7JGAS8Gkt3b0='; img-src data:; connect-src 'self' https://api.github.com; base-uri 'none'; form-action 'none'; frame-ancestors 'none'";
}  // namespace soriq::ui
