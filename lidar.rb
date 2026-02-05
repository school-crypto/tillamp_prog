require 'ruby2d'
require 'serialport'
require 'thread'

set title: 'Lidar projekt'
set width: 2000
set height: 1000
set fullscreen: true

cx = Window.width / 2.0
cy = Window.height.to_f 
radius = 1000.0          
PIXELS_PER_MM = 1.0

PORT = 'COM11'  
BAUD = 115200
sp = SerialPort.new(PORT, BAUD)
sp.read_timeout = 100

data_queue = Queue.new

beam_angle_deg = 0      
target_angle_deg = 0   
beam_speed_deg = 5      

beam = Line.new(
  x1: cx, y1: cy,
  x2: cx, y2: cy - radius,
  width: 5,
  z: 10,
  color: 'lime'
)

Circle.new(
  x: cx,
  y: cy,
  radius: radius,
  sectors: 180,
  color: 'olive'
)

dots = {} 

def plot_dot(distance_px, angle_deg, cx, cy, dots) 
  rad = angle_deg * Math::PI / 180 
  # if (distance_px == 0)
  #   dots.delete(angle_deg)
  # end
  if (dots[angle_deg])
    dots[angle_deg].remove
  end
  dots[angle_deg] = Circle.new(
    x: cx + distance_px * Math.cos(rad),
    y: cy - distance_px * Math.sin(rad),
    radius: 5,
    color: 'lime'
  )
end

Thread.new do
  loop do
    begin
      line = sp.gets
      next if (line.nil?)
      line.strip!
      parts = line.split(",")
      next unless parts.length == 2
      distance_mm = parts[0].to_f
      angle_deg   = parts[1].to_f
      data_queue << { distance: distance_mm, angle: angle_deg }
    rescue
      next
    end
  end
end

update do
  until (data_queue.empty?)
    measurement = data_queue.pop
    distance_px = measurement[:distance] * PIXELS_PER_MM
    target_angle_deg = measurement[:angle]
    plot_dot(distance_px, target_angle_deg, cx, cy, dots)
  end

  if ((beam_angle_deg - target_angle_deg).abs > beam_speed_deg)
    if (beam_angle_deg < target_angle_deg)
      beam_angle_deg += beam_speed_deg
    else
      beam_angle_deg -= beam_speed_deg
    end
  else
    beam_angle_deg = target_angle_deg
  end

  rad = beam_angle_deg * Math::PI / 180
  beam.x2 = cx + radius * Math.cos(rad)
  beam.y2 = cy - radius * Math.sin(rad)
end

show
