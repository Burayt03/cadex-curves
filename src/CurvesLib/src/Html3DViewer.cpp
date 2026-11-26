#include "Curves/Html3DViewer.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Curves/Circle.h"
#include "Curves/Curve.h"
#include "Curves/Ellipse.h"
#include "Curves/Helix.h"

namespace {

constexpr double kPi = 3.1415926535897932384626433832795;
constexpr int kSamples = 240;

std::string Number(double value) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(4) << value;
    return stream.str();
}

std::string VecJson(const curves::Vec3& v) {
    return "[" + Number(v.x) + "," + Number(v.y) + "," + Number(v.z) + "]";
}

curves::Vec3 World(const curves::Vec3& local, const curves::Vec3& offset) {
    return curves::Vec3(local.x * curves::kViewerDisplayScale + offset.x,
                        local.y * curves::kViewerDisplayScale + offset.y,
                        local.z * curves::kViewerDisplayScale + offset.z);
}

double MaxParameter(const curves::Curve& curve) {
    if (dynamic_cast<const curves::Helix*>(&curve) != nullptr) {
        return 6.0 * kPi;
    }
    return 2.0 * kPi;
}

const char* ColorFor(const curves::Curve& curve) {
    if (dynamic_cast<const curves::Circle*>(&curve) != nullptr) {
        return "#b1462e";
    }
    if (dynamic_cast<const curves::Ellipse*>(&curve) != nullptr) {
        return "#316c93";
    }
    return "#487a55";
}

const char* kHtmlTemplate = R"HTML(<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<title>Curve register / 3D</title>
<style>
  :root {
    --paper:#e9e5d8; --card:#f4f0e3; --ink:#242821;
    --muted:#6b705f; --line:#b9b6a4;
    --rust:#b1462e; --moss:#487a55; --steel:#316c93;
  }
  html, body { margin:0; padding:0; width:100%; height:100%; overflow:hidden;
               background:var(--paper); color:var(--ink);
               font-family:"Courier New",Courier,monospace; }
  body::before { content:""; position:absolute; inset:0; pointer-events:none;
    background-image:linear-gradient(rgba(36,40,33,.055) 1px,transparent 1px),
                     linear-gradient(90deg,rgba(36,40,33,.055) 1px,transparent 1px);
    background-size:24px 24px; opacity:.75; }
  #panel { position:absolute; left:18px; top:18px; z-index:10; width:322px;
           max-height:calc(100vh - 36px); overflow:auto; box-sizing:border-box;
           padding:14px 14px 12px; background:var(--card);
           border:1px solid var(--ink); box-shadow:4px 4px 0 var(--ink); }
  #panel h1 { font-size:13px; letter-spacing:.18em; text-transform:uppercase;
              margin:0; padding-bottom:8px; border-bottom:2px solid var(--ink); }
  .meta { font-size:10px; color:var(--muted); margin:6px 0 12px; letter-spacing:.04em; }
  .item { font-size:11px; line-height:1.4; padding:7px 8px 7px 10px; margin:0 0 6px;
          cursor:pointer; border:1px solid #c9c6b5; border-left:4px solid #888;
          background:#faf7ec; }
  .item:hover { border-color:var(--ink); background:#fffdf4; }
  .item input { float:right; margin:1px 0 0 6px; cursor:pointer; accent-color:var(--ink); }
  .item .num { display:inline-block; min-width:22px; color:var(--muted); }
  .item .kind { text-transform:uppercase; letter-spacing:.08em; font-weight:bold; }
  .item .meta-line { color:var(--muted); padding-left:22px; }
  button { background:var(--card); color:var(--ink); border:1px solid var(--ink);
           border-radius:0; padding:3px 7px; font:11px "Courier New",monospace;
           letter-spacing:.05em; text-transform:uppercase; cursor:pointer; }
  button:hover { background:var(--ink); color:var(--paper); }
  #bulk { margin-bottom:10px; display:flex; gap:6px; }
  .label { color:var(--ink); background:#f4f0e3ee; border:1px solid var(--ink);
           padding:2px 5px; font-size:10px; white-space:nowrap; }
  .axis-label { font-size:18px; font-weight:bold; padding:0 4px;
                background:var(--card); border:1px solid currentColor; }
  .axis-key { font-size:10px; margin-top:12px; padding-top:8px;
              border-top:1px dashed var(--line); color:var(--muted); }
  .axis-key span { font-weight:bold; }
  #hint { position:absolute; right:18px; bottom:16px; z-index:10; font-size:10px;
          color:var(--ink); background:var(--card); border:1px solid var(--ink);
          padding:5px 8px; letter-spacing:.04em; }
  #stamp { position:absolute; right:18px; top:18px; z-index:10; text-align:right;
           font-size:10px; color:var(--muted); letter-spacing:.14em;
           text-transform:uppercase; line-height:1.5; }
</style>
</head>
<body>
<div id="panel">
  <h1>Curve register</h1>
  <div class="meta">sheet 01 &middot; t = &pi;/4 marked &middot; tick = 1 unit</div>
  <div id="bulk"><button id="hideAll">Hide all</button><button id="showAll">Show all</button></div>
  <div id="list"></div>
  <div class="axis-key">
    <label><input type="checkbox" id="axesToggle" checked> XYZ axes</label><br>
    <span style="color:#b1462e">X</span> &nbsp; <span style="color:#487a55">Y</span> &nbsp;
    <span style="color:#316c93">Z</span> &nbsp;&middot;&nbsp; 3 cells
  </div>
</div>
<div id="stamp">parametric curves<br>3d register / 01</div>
<div id="hint">LEFT DRAG ORBIT &nbsp;&middot;&nbsp; WHEEL ZOOM &nbsp;&middot;&nbsp; RIGHT DRAG PAN</div>

<script src="viewer/three.min.js"></script>
<script src="viewer/OrbitControls.js"></script>
<script src="viewer/CSS2DRenderer.js"></script>
<script>
const CURVES_DATA = __CURVES_DATA__;

const scene = new THREE.Scene();
scene.background = new THREE.Color(0xe9e5d8);

const camera = new THREE.PerspectiveCamera(55, window.innerWidth / window.innerHeight, 0.1, 1000);

camera.up.set(0, 0, 1);
camera.position.set(20, 20, 15);

const renderer = new THREE.WebGLRenderer({ antialias: true });
renderer.setSize(window.innerWidth, window.innerHeight);
renderer.setPixelRatio(Math.min(window.devicePixelRatio, 2));
document.body.appendChild(renderer.domElement);

const labelRenderer = new THREE.CSS2DRenderer();
labelRenderer.setSize(window.innerWidth, window.innerHeight);
labelRenderer.domElement.style.position = 'absolute';
labelRenderer.domElement.style.top = '0px';
labelRenderer.domElement.style.pointerEvents = 'none';
document.body.appendChild(labelRenderer.domElement);

const controls = new THREE.OrbitControls(camera, renderer.domElement);
controls.enableDamping = true;
controls.dampingFactor = 0.08;
controls.target.set(0, 0, 0);
window.viewer = { camera: camera, controls: controls, scene: scene };

const grid = new THREE.GridHelper(50, 50, 0x919684, 0xc6c3b3);
grid.rotation.x = Math.PI / 2;
scene.add(grid);
scene.add(new THREE.AmbientLight(0xffffff, 0.85));
const keyLight = new THREE.DirectionalLight(0xfff2d8, 0.75);
keyLight.position.set(12, -14, 20);
scene.add(keyLight);


const axesGroup = new THREE.Group();
function makeAxis(direction, color, name) {

  const length = 3;
  const headLength = 0.5;
  const shaftLength = length - headLength;
  const up = new THREE.Vector3(0, 1, 0);
  const orientation = new THREE.Quaternion().setFromUnitVectors(up, direction);

  const shaft = new THREE.Mesh(
    new THREE.CylinderGeometry(0.08, 0.08, shaftLength, 14),
    new THREE.MeshStandardMaterial({ color: color, roughness: 0.5 })
  );
  shaft.quaternion.copy(orientation);
  shaft.position.copy(direction.clone().multiplyScalar(shaftLength / 2));
  axesGroup.add(shaft);

  const head = new THREE.Mesh(
    new THREE.ConeGeometry(0.22, headLength, 18),
    new THREE.MeshStandardMaterial({ color: color, roughness: 0.5 })
  );
  head.quaternion.copy(orientation);
  head.position.copy(direction.clone().multiplyScalar(length - headLength / 2));
  axesGroup.add(head);

  const tag = document.createElement('div');
  tag.className = 'axis-label';
  tag.style.color = '#' + color.toString(16).padStart(6, '0');
  tag.textContent = name;
  const axisLabel = new THREE.CSS2DObject(tag);
  axisLabel.position.copy(direction.clone().multiplyScalar(length + 0.4));
  axesGroup.add(axisLabel);
}
makeAxis(new THREE.Vector3(1, 0, 0), 0xb1462e, 'X');
makeAxis(new THREE.Vector3(0, 1, 0), 0x487a55, 'Y');
makeAxis(new THREE.Vector3(0, 0, 1), 0x316c93, 'Z');
scene.add(axesGroup);

document.getElementById('axesToggle').addEventListener('change', function (event) {
  axesGroup.visible = event.target.checked;
});

const list = document.getElementById('list');
const visibilityBoxes = [];

CURVES_DATA.curves.forEach(function (curve, index) {
  const points = curve.points.map(function (p) { return new THREE.Vector3(p[0], p[1], p[2]); });
  const path = new THREE.CatmullRomCurve3(points, curve.closed);
  const tube = new THREE.Mesh(
    new THREE.TubeGeometry(path, points.length - 1, 0.055, 8, curve.closed),
    new THREE.MeshStandardMaterial({ color: curve.color, roughness: 0.55, metalness: 0.05 })
  );
  scene.add(tube);

  const marker = new THREE.Mesh(
    new THREE.SphereGeometry(0.1, 16, 16),
    new THREE.MeshBasicMaterial({ color: 0x242821 })
  );
  marker.position.fromArray(curve.marker);
  scene.add(marker);

  const guide = new THREE.Line(
    new THREE.BufferGeometry().setFromPoints([
      new THREE.Vector3(0, 0, 0),
      new THREE.Vector3(curve.offset[0], curve.offset[1], curve.offset[2])
    ]),
    new THREE.LineDashedMaterial({
      color: curve.color, dashSize: 0.3, gapSize: 0.2, transparent: true, opacity: 0.28
    })
  );
  guide.computeLineDistances();
  scene.add(guide);

  const o = curve.offset;
  const positionText = 'X ' + o[0].toFixed(2) + ' · Y ' + o[1].toFixed(2) + ' · Z ' + o[2].toFixed(2);
  const tag = document.createElement('div');
  tag.className = 'label';
  tag.textContent = curve.type;
  const label = new THREE.CSS2DObject(tag);
  label.position.fromArray(curve.marker);
  scene.add(label);

  const item = document.createElement('div');
  item.className = 'item';
  item.style.borderLeftColor = curve.color;
  const number = (index + 1 < 10 ? '0' : '') + (index + 1);
  item.innerHTML = '<span class="num">' + number + '</span>' +
                   '<span class="kind">' + curve.type + '</span><br>' +
                   '<span class="meta-line">' + positionText + '</span>';

  const visibility = document.createElement('input');
  visibility.type = 'checkbox';
  visibility.checked = true;
  visibility.title = 'Show / hide this curve';
  visibility.addEventListener('click', function (event) { event.stopPropagation(); });
  visibility.addEventListener('change', function () {
    const visible = visibility.checked;
    tube.visible = visible;
    marker.visible = visible;
    label.visible = visible;
    guide.visible = visible;
  });
  item.insertBefore(visibility, item.firstChild);

  item.addEventListener('click', function () {
    controls.target.set(curve.offset[0], curve.offset[1], curve.offset[2]);
  });
  list.appendChild(item);
  visibilityBoxes.push(visibility);
});

function setAllVisible(visible) {
  visibilityBoxes.forEach(function (box) {
    box.checked = visible;
    box.dispatchEvent(new Event('change'));
  });
}
document.getElementById('hideAll').addEventListener('click', function () { setAllVisible(false); });
document.getElementById('showAll').addEventListener('click', function () { setAllVisible(true); });
window.viewer.visibilityBoxes = visibilityBoxes;

window.addEventListener('resize', function () {
  camera.aspect = window.innerWidth / window.innerHeight;
  camera.updateProjectionMatrix();
  renderer.setSize(window.innerWidth, window.innerHeight);
  labelRenderer.setSize(window.innerWidth, window.innerHeight);
});

function animate() {
  requestAnimationFrame(animate);
  controls.update();
  renderer.render(scene, camera);
  labelRenderer.render(scene, camera);
}
animate();
</script>
</body>
</html>
)HTML";

} 

namespace curves {

void WriteCurves3DHtml(const std::vector<std::shared_ptr<Curve>>& allCurves,
                       const std::vector<Vec3>& offsets,
                       const std::string& filePath) {
    std::ostringstream json;
    json << "{\"curves\":[";

    for (std::size_t i = 0; i < allCurves.size(); ++i) {
        if (!allCurves[i]) {
            continue;
        }

        const Curve& curve = *allCurves[i];
        const Vec3 offset = i < offsets.size() ? offsets[i] : Vec3();
        const double lastT = MaxParameter(curve);

        if (i != 0) {
            json << ',';
        }

        json << "{\"type\":\"" << curve.TypeName()
             << "\",\"color\":\"" << ColorFor(curve)
             << "\",\"offset\":" << VecJson(offset)
             << ",\"marker\":" << VecJson(World(curve.Evaluate(kPi / 4.0).point, offset))
             << ",\"closed\":" << (dynamic_cast<const Helix*>(&curve) ? "false" : "true")
             << ",\"points\":[";

        for (int j = 0; j <= kSamples; ++j) {
            if (j != 0) {
                json << ',';
            }
            const double t = lastT * static_cast<double>(j) / kSamples;
            json << VecJson(World(curve.Evaluate(t).point, offset));
        }

        json << "]}";
    }

    json << "]}";

    std::ofstream out(filePath);
    if (!out) {
        throw std::runtime_error("Cannot open HTML file for writing: " + filePath);
    }

    const std::string html = kHtmlTemplate;
    const std::string placeholder = "__CURVES_DATA__";
    const std::string::size_type pos = html.find(placeholder);
    if (pos == std::string::npos) {
        throw std::runtime_error("Invalid HTML template");
    }

    out.write(html.data(), static_cast<std::streamsize>(pos));
    const std::string data = json.str();
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
    out.write(html.data() + pos + placeholder.size(),
              static_cast<std::streamsize>(html.size() - pos - placeholder.size()));
}
} 
