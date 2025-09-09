import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation, FFMpegWriter
from mpl_toolkits.mplot3d import Axes3D
import os

output_dir = "../output"
steps = 1000

# Carrega todos os arquivos CSV como um volume 3D (frames[t][y][x])
frames = []
for i in range(steps):
    file = os.path.join(output_dir, f"step_{i:03}.csv")
    data = np.loadtxt(file, delimiter=",")
    frames.append(data)

frames = np.array(frames)  # shape: (steps, ny, nx)
ny, nx = frames[0].shape

# Cria a malha para plotagem 3D
x = np.arange(nx)
y = np.arange(ny)
X, Y = np.meshgrid(x, y)

fig = plt.figure()
ax = fig.add_subplot(111, projection='3d')

# Plota o frame inicial
Z = frames[0]
surf = ax.plot_surface(X, Y, Z, cmap='viridis')

# Configura o eixo
ax.set_zlim(0, 1)
ax.set_title("Fluido - Passo 0")
ax.set_xlabel("X")
ax.set_ylabel("Y")
ax.set_zlabel("Velocidade")

def update(frame):
    ax.clear()
    Z = frames[frame]
    ax.plot_surface(X, Y, Z, cmap='viridis')
    ax.set_zlim(0, 1)
    ax.set_title(f"Fluido - Passo {frame}")
    ax.set_xlabel("X")
    ax.set_ylabel("Y")
    ax.set_zlabel("Velocidade")
    return []

# Cria a animação
anim = FuncAnimation(fig, update, frames=len(frames), interval=100)

# Salva o vídeo
writer = FFMpegWriter(fps=10)
video_path = "fluid_simulation_3d.mp4"
anim.save(video_path, writer=writer)

print(f"✅ Animação 3D salva como {video_path}")
