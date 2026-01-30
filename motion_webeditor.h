#ifndef MOTION_WEBEDITOR_H
#define MOTION_WEBEDITOR_H

const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<title>Motion Composer</title>

<script src="https://code.jquery.com/jquery-3.6.0.min.js"></script>
<link rel="stylesheet" href="https://code.jquery.com/ui/1.13.2/themes/base/jquery-ui.css">
<script src="https://code.jquery.com/ui/1.13.2/jquery-ui.min.js"></script>

<style>
body { background:#121212; color:#eee; font-family:Arial; text-align:center; }
h2 { color:#00bfff; }

.block {
  border:1px solid #444;
  padding:12px;
  margin:12px;
  border-radius:10px;
  background:#1e1e1e;
  text-align:left;
  transition:0.3s;
}

.block.active {
  background:#3a0f0f;
  border-color:#ff4444;
  box-shadow:0 0 10px #ff000055;
}

.sliderLabel { margin-top:10px; }
.rangeVal { font-weight:bold; margin-left:10px; }
button { margin-top:8px; }


/* ========================= */
/* 🎚 JQUERY UI SLIDER STYLE */
/* ========================= */

/* Dunne slider balk */
.ui-slider {
  height:6px !important;
  background:#333 !important;
  border:none !important;
  border-radius:4px;
}

/* Gekleurde range tussen min/max */
.ui-slider-range {
  background:#007bff !important; /* blauw */
  height:6px !important;
}

/* Blauwe schuifknoppen */
.ui-slider-handle {
  width:16px !important;
  height:16px !important;
  top:-5px !important;
  border-radius:50%;
  border:none !important;
  background:#007bff !important;
  box-shadow:0 0 6px #007bff88;
  cursor:pointer;
  transition:0.2s;
}

/* Hover effect */
.ui-slider-handle:hover {
  transform:scale(1.2);
  box-shadow:0 0 10px #00aaff;
}


/* Extra ruimte rond de dubbele sliders */
.sliderLabel {
  margin-top:12px;
  margin-bottom:12px;   /* ruimte onder de slider */
}

/* Ruimte direct rond het slider element zelf */
.ui-slider {
  margin-top:10px !important;
  margin-bottom:10px !important;
}

/* Waardetekst iets losser van slider */
.rangeVal {
  display:inline-block;
  margin-top:6px;
}


</style>

</head>

<body>
<h2>Motion Composer</h2>

<label>
SPEED SCALE
<input type="range" min="1" max="10" step="0.1" id="speedScaleSlider" value="3.0">
<span id="speedScaleVal">3.0</span>
</label>

<label>
Draairichting override
<input type="checkbox" id="dirSwitch" checked>
</label>

<div id="blocksContainer"></div>
<button id="addBlock">+ Block</button>

<h3>Status</h3>
<p>Speed: <span id="statusSpeed">0</span></p>
<p>Direction: <span id="statusDir">Vooruit</span></p>

<script>
function makeRangeSlider(div, cls, min, max, v1, v2, idx){
  div.find(cls).slider({
    range:true,
    min:min,
    max:max,
    values:[v1,v2],
    slide:function(e,ui){
      div.find(cls+"Val").text(ui.values[0]+" - "+ui.values[1]);
      $.get("/setBlock?index="+idx+"&field="+cls.substring(1)+"Min&value="+ui.values[0]);
      $.get("/setBlock?index="+idx+"&field="+cls.substring(1)+"Max&value="+ui.values[1]);
    }
  });
}

function addBlockDiv(idx, b){
  let html = `<div class="block" data-index="${idx}">
    <label>Type:
      <select class="blockType">
        <option value="0">CONSTANT</option>
        <option value="1">ENVELOPE</option>
        <option value="2">TREMOR</option>
        <option value="3">PULSE</option>
        <option value="4">CHAOS</option>
        <option value="5">DIR_PLAY</option>
        <option value="6">PAUSE</option>
      </select>
    </label>

    <div class="sliderLabel">Speed Range: <span class="rangeVal speedSliderVal"></span>
      <div class="speedSlider"></div>
     
    </div>

    <div class="sliderLabel">Duration Range: <span class="rangeVal durSliderVal"></span>
      <div class="durSlider"></div>
     
    </div>

    <label>Randomness
      <input type="range" class="randomness" min="0" max="1" step="0.01" value="${b.randomness}">
      <span class="rangeVal">${b.randomness}</span>
    </label>

    <label>Intensity
      <input type="range" class="intensity" min="0" max="100" value="${b.intensity}">
      <span class="rangeVal">${b.intensity}</span>
    </label>

    <button class="removeBlock">- Block</button>
  </div>`;

  $('#blocksContainer').append(html);
  let div = $('#blocksContainer .block').last();

  makeRangeSlider(div,'.speedSlider',50,2000,b.minSpeed,b.maxSpeed,idx);
  makeRangeSlider(div,'.durSlider',1,30,b.minDuration,b.maxDuration,idx);

  div.find('.speedSliderVal').text(b.minSpeed+" - "+b.maxSpeed);
  div.find('.durSliderVal').text(b.minDuration+" - "+b.maxDuration);

  div.find('.blockType').val(b.type);
}

function loadBlocks(){
  $.getJSON("/getBlocks", function(data){
    $('#blocksContainer').empty();
    data.forEach((b,i)=>addBlockDiv(i,b));
  });
}

$(function(){
  loadBlocks();

  $('#addBlock').click(()=>$.get("/addBlock",loadBlocks));
  $(document).on('click','.removeBlock',function(){
    $.get("/removeBlock?index="+$(this).closest('.block').data('index'),loadBlocks);
  });

  $(document).on('input','.randomness,.intensity',function(){
    let div=$(this).closest('.block');
    let idx=div.data('index');
    let field=$(this).attr('class');
    let val=$(this).val();
    $(this).next('span').text(val);
    $.get("/setBlock?index="+idx+"&field="+field+"&value="+val);
  });

  $('#speedScaleSlider').on('input',function(){
    $('#speedScaleVal').text($(this).val());
    $.get("/setSpeedScale?value="+$(this).val());
  });

  $('#dirSwitch').on('change',function(){
    $.get("/direction?value="+$(this).prop('checked'));
  });

  setInterval(function(){
    $.getJSON("/status",function(d){
      $('#statusSpeed').text(d.stepsPerSec);
      $('#statusDir').text(d.direction);

      $('.block').removeClass('active');
      $('.block[data-index="'+d.currentBlock+'"]').addClass('active');
    });
  },200);
});
</script>
</body>
</html>
)rawliteral";

#endif
