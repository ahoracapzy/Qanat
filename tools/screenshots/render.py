"""Renders the app's real QML pages to clean screenshots (docs/screenshots/raw), with fake controllers.

Not meant to be run by hand: tools/screenshots/build.sh prepares everything this needs.
"""
import subprocess, pathlib, sys, os, shutil, io, contextlib
Q = os.environ["QT_PREFIX"]
WORK = pathlib.Path(os.environ["SHOT_WORK"])
QML = str(WORK / "qmlwin")
ENV = dict(os.environ, QML2_IMPORT_PATH=f"{Q}/lib/qt6/qml", QT_PLUGIN_PATH=f"{Q}/lib/qt6/plugins", QT_SCALE_FACTOR="2",
           SHOT_RCC=str(WORK / "images.rcc"))
BASE="""
const fn0 = function(){};
({
 PageController: { safeAreaBottomMargin: 0, safeAreaTopMargin: 0, imeHeight: 0, goToPage: fn0, closePage: fn0, showNotificationMessage: fn0, showErrorMessage: fn0,
                   showBusyIndicator: fn0, goToPageHome: fn0, isTriggeredByConnectButton: false, isStartPageVisible: function(){return START}, closeApplication: fn0 },
 IsMacOsNeBuild: false, IsPlayBuild: false, IsMacOsBuild: false, IsIosBuild: false, IsAndroidBuild: false,
 LanguageUiController: { getLineHeightAppend: function(){ return 0 }, currentLanguageName: "English", getCurrentSiteUrl: function(){ return "https://github.com/ahoracapzy/Qanat" } },
 ConnectionController: { isConnected: CONNECTED, isConnectionInProgress: false, connectionStateText: CONNECTED ? "Connected" : "Connect", hasTrafficStats: true,
   downloadSpeedText: "12.4 MB/s", uploadSpeedText: "1.38 MB/s", downloadTotalText: "1.52 GB", uploadTotalText: "184 MB", connectedTimeText: "01:02:05", isConnectionInProgress: false },
 AppSplitTunnelingController: { isSplitTunnelingEnabled: false },
 ContainersModelFilters: { getReadAccessProtocolsListFilters: function(){return []}, getWriteAccessProtocolsListFilters: function(){return []} },
 SettingsController: { isDevGatewayEnv: false, isAmneziaDnsEnabled: function(){return true}, isAutoHealEnabled: function(){return true}, isAutoSwitchProtocolEnabled: function(){return true},
   toggleAmneziaDns: fn0, toggleAutoHeal: fn0, toggleAutoSwitchProtocol: fn0, isOnTv: function(){return false}, isCameraPresent: function(){return true},
   isLoggingEnabled: false, getInstallationUuid: function(){return "x"}, exportLogsFile: fn0, restoreAppConfig: fn0, backupAppConfig: fn0,
   autoStartEnabled: true, startMinimized: false, isAutoConnectEnabled: function(){return false}, toggleAutoConnect: fn0, toggleAutoStart: fn0, toggleStartMinimized: fn0,
   isNewsNotificationsEnabled: function(){return true}, toggleNewsNotificationsEnabled: fn0, isNotificationPermissionGranted: true, requestNotificationPermission: fn0,
   isScreenshotsEnabled: function(){return true}, toggleScreenshotsEnabled: fn0, clearSettings: fn0, isDevModeEnabled: false, enableDevMode: fn0,
   getAppVersion: function(){ return "1.1.0.0 (Nov 28 2026)" }, isKillSwitchEnabled: true, strictKillSwitchEnabled: false, primaryDns: "", secondaryDns: "" },
 ServersUiController: { adDescription: '', adHeader: '', isAdVisible: false, defaultServerDefaultContainerName: 'AmneziaWG', defaultServerHasOutdatedAwgContainer: false, isServerCountrySelectionAvailable: function(){return false}, isServerHasWriteAccess: function(){return true}, serverAdEndpoint: function(){return ''}, serverDefaultContainer: function(){return 0}, processedContainerIndex: 0, setDefaultContainer: fn0, defaultServerDescriptionCollapsed: 'AmneziaWG | 203.0.113.10', defaultServerImagePathCollapsed: '', defaultServerName: 'Server 1', hasServersFromGatewayApi: false, hasServerWithWriteAccess: function(){return false}, setDefaultServerAtIndex: fn0, isDefaultServerCurrentlyProcessed: function(){return false}, isDefaultServerFromApi: false, setProcessedServerId: fn0,
   getAllInstalledServicesName: function(){return ""}, isServerFromApi: function(){return false}, processedServerId: "srv1", defaultServerId: "srv1",
   serverHasOutdatedAwgContainer: function(){return false}, isDefaultServerDefaultContainerHasSplitTunneling: true },
 InstallController: { checkSshConnection: fn0, setProcessedServerCredentials: fn0, ipAddressRegExp: function(){ return /.*/ } },
 ImportController: { extractConfigFromData: fn0, extractConfigFromFile: fn0, startDecodingQr: fn0 },
 SubscriptionUiController: { availableProtocols: function(){return []}, currentProtocol: function(){return ''}, setCurrentProtocol: fn0, updateServiceFromGateway: fn0, restoreServiceFromStore: fn0, getAccountInfo: fn0 },
 SystemController: { getFileName: function(){return ""} },
 NewsModel: { hasUnread: false },
 __models: { DefaultServerContainersModel: { roles: ['name','description','isInstalled'], rows: [
    {name:'AmneziaWG', description:'AmneziaWG is a special protocol from the Amnezia project based on WireGuard. It provides high connection speed and ensures stable operation even in the most challenging network conditions.', isInstalled:true},
    {name:'XRay', description:'XRay with REALITY masks VPN traffic as web traffic and protects against active probing. It is highly resistant to detection and offers high speed.', isInstalled:true},
    {name:'OpenVPN', description:'OpenVPN is the most popular VPN protocol, with flexible configuration options. It uses its own security protocol with SSL/TLS for key exchange.', isInstalled:true},
    {name:'WireGuard', description:'WireGuard - popular VPN protocol with high performance, high speed and low power consumption.', isInstalled:false} ] }, ServersModel: { roles: ['name','serverDescription','serverId','isServerFromGatewayApi','isSubscriptionExpired','isSubscriptionExpiringSoon'],
    rows: [ {name:'Server 1', serverDescription:'AmneziaWG | 203.0.113.10', serverId:'srv1', isServerFromGatewayApi:false, isSubscriptionExpired:false, isSubscriptionExpiringSoon:false},
            {name:'Server 2', serverDescription:'AmneziaWG | 198.51.100.7', serverId:'srv2', isServerFromGatewayApi:false, isSubscriptionExpired:false, isSubscriptionExpiringSoon:false} ] } }, ApiNewsController: { fetchNews: fn0 },
 UpdateController: { version: "1.2.0.0", description: "Smarter, faster, repairs itself on blocked networks.", tags: ["new"], newFeatures: ["Repairs a stalled connection and switches protocol","Live speed and data used"],
   improvements: ["Updates come from your own server"], bugFixes: ["The app version now matches the release"], isMandatory: false, isBlocked: false, daysLeft: 0, isStoreUpdate: false,
   releaseInfoText: "28 Nov · 1.2.0.0", updateState: 0, isCheckRunning: false, checkForUpdates: fn0, install: fn0, retry: fn0, update: fn0 },
 IpSplitTunnelingController: { isSplitTunnelingEnabled: true, routeMode: 0, addSite: fn0, removeSite: fn0, removeSites: fn0, exportSites: fn0, importSites: fn0, toggleSplitTunneling: fn0 }
})
"""
def stub(name, over="", connected="false", start="false"):
    js=BASE.replace("CONNECTED",connected).replace("START",start)
    p=pathlib.Path(str(WORK / f"stub_{name}.js"))
    if over: js=js.rstrip().rstrip(")")  # placeholder, overrides handled by merge below
    p.write_text(BASE.replace("CONNECTED",connected).replace("START",start)); return p
def qml(name, page, tab=None, h=712):
    p=pathlib.Path(str(WORK / f"page_{name}.qml"))
    bar = "" if tab is None else f'''
  TabBarType {{ id: tb; anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom; currentIndex: {tab}
    TabBarButtonType {{ text: "Home"; icon.source: "qrc:/images/controls/home.svg" }}
    TabBarButtonType {{ text: "Share"; visible: false; icon.source: "qrc:/images/controls/share-2.svg" }}
    TabBarButtonType {{ text: "Settings"; icon.source: "qrc:/images/controls/settings.svg" }}
    TabBarButtonType {{ text: "Add"; icon.source: "qrc:/images/controls/plus.svg" }} }}'''
    hdr = "" if tab is None else f'import "file://{QML}/Controls2"\n'
    bottom = "0" if tab is None else "tb.height"
    p.write_text(f'''import QtQuick
{hdr}Item {{ width: 560; height: {h}
  Rectangle {{ anchors.fill: parent; color: "#0E0E11" }}
  Loader {{ anchors.fill: parent; anchors.bottomMargin: {bottom}; source: "file://{QML}/Pages2/{page}.qml" }}{bar} }}''')
    return p
def shot(name, page, connected="false", start="false", tab=None, h=712):
    s=stub(name,connected=connected,start=start); q=qml(name,page,tab,h)
    (WORK / "out").mkdir(exist_ok=True); out=str(WORK / "out" / f"{name}.png")
    r=subprocess.run([str(WORK / "shot"), f"{QML}/Modules;{WORK}/stubmods;{QML}", str(q), out, "560",str(h),"1", str(s)],env=ENV,capture_output=True,text=True)
    errs=[l for l in (r.stderr+r.stdout).splitlines() if l.strip() and not any(k in l for k in ("locale","UTF","reconfigure","manual","more information","font id"))]
    print(f"{name}: exit={r.returncode} warnings={len(errs)}")
    for l in errs[:6]: print("   ",l[-170:])
JOBS = [
    ("01-add-connection", "PageSetupWizardConfigSource", dict(start="true", tab=3)),
    ("02-server-ssh", "PageSetupWizardCredentials", {}),
    ("03-home", "PageHome", dict(tab=0)),
    ("04-home-connected", "PageHome", dict(connected="true", tab=0)),
    ("05-servers", "PageHomeDrawer", dict(tab=0)),
    ("06-protocols", "PageHomeProtocols", dict(tab=0)),
    ("07-settings", "PageSettings", dict(tab=2)),
    ("08-connection", "PageSettingsConnection", {}),
    ("09-killswitch", "PageSettingsKillSwitch", {}),
    ("10-dns", "PageSettingsDns", {}),
    ("11-application", "PageSettingsApplication", {}),
    ("12-backup", "PageSettingsBackup", {}),
    ("13-about", "PageSettingsAbout", dict(h=840)),
    ("14-update", "PageUpdate", {}),
]

if __name__ == "__main__":
    dest = pathlib.Path(sys.argv[1])
    dest.mkdir(parents=True, exist_ok=True)
    for name, page, kw in JOBS:
        with contextlib.redirect_stdout(io.StringIO()):
            shot(name, page, **kw)
        shutil.copy(WORK / "out" / f"{name}.png", dest / f"{name}.png")
        print("rendered", name)
