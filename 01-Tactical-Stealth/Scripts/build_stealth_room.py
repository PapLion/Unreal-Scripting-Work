import unreal

editor_level_lib = unreal.EditorLevelLibrary
actor_sub = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
level_sub = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)

MAP_PATH = "/Game/Maps/L_StealthShowcase"

# Create a fresh level
level_sub.new_level(MAP_PATH)

cube_mesh = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Cube.Cube")

def spawn_box(name, loc, scale):
    actor = actor_sub.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(*loc), unreal.Rotator(0, 0, 0))
    actor.set_actor_label(name)
    mesh_comp = actor.get_component_by_class(unreal.StaticMeshComponent)
    mesh_comp.set_static_mesh(cube_mesh)
    actor.set_actor_scale3d(unreal.Vector(*scale))
    return actor

# 1. Enclosed room (2400 x 1800 x 500) for dramatic Lumen light/shadow contrast
spawn_box("Floor", (0, 0, -25), (24.0, 18.0, 0.5))
spawn_box("Ceiling", (0, 0, 500), (24.0, 18.0, 0.5))
spawn_box("Wall_North", (0, -900, 250), (24.0, 0.5, 5.0))
spawn_box("Wall_South", (0, 900, 250), (24.0, 0.5, 5.0))
spawn_box("Wall_West", (-1200, 0, 250), (0.5, 18.0, 5.0))
spawn_box("Wall_East", (1200, 0, 250), (0.5, 18.0, 5.0))

# 2. Cover pillars & shadow alcove partitions
spawn_box("Pillar_NW", (-350, -320, 200), (1.8, 1.8, 4.0))
spawn_box("Pillar_NE", (350, -320, 200), (1.8, 1.8, 4.0))
spawn_box("Pillar_SW", (-350, 320, 200), (1.8, 1.8, 4.0))
spawn_box("Pillar_SE", (350, 320, 200), (1.8, 1.8, 4.0))
spawn_box("ShadowAlcove_Wall", (-800, -420, 160), (0.4, 5.0, 3.2))
spawn_box("LowCover_Center", (0, 0, 65), (2.2, 0.8, 1.3))

# 3. Dramatic Lumen SpotLights (overhead corridor lights linked to switch)
def spawn_spot(name, loc, rot, intensity, color, atten, outer_angle):
    light = actor_sub.spawn_actor_from_class(unreal.SpotLight, unreal.Vector(*loc), unreal.Rotator(*rot))
    light.set_actor_label(name)
    comp = light.get_component_by_class(unreal.SpotLightComponent)
    comp.set_intensity(intensity)
    comp.set_light_color(unreal.LinearColor(*color))
    comp.set_attenuation_radius(atten)
    comp.set_outer_cone_angle(outer_angle)
    comp.set_inner_cone_angle(outer_angle * 0.55)
    return light

spot_center = spawn_spot("Spot_Overhead_Center", (0, 0, 460), (-90, 0, 0), 8500.0, (1.0, 0.90, 0.72, 1.0), 1100.0, 44.0)
spot_east = spawn_spot("Spot_Overhead_East", (650, 0, 460), (-90, 0, 0), 7500.0, (0.70, 0.85, 1.0, 1.0), 1000.0, 40.0)
spot_north = spawn_spot("Spot_Overhead_North", (0, -560, 460), (-90, 0, 0), 6500.0, (1.0, 0.92, 0.80, 1.0), 950.0, 38.0)

# Subtle cool fill light in the entry so the room is readable even when overhead lights are off
entry_light = actor_sub.spawn_actor_from_class(unreal.PointLight, unreal.Vector(-980, 520, 260), unreal.Rotator(0, 0, 0))
entry_light.set_actor_label("Point_Entry_Accent")
entry_comp = entry_light.get_component_by_class(unreal.PointLightComponent)
entry_comp.set_intensity(900.0)
entry_comp.set_light_color(unreal.LinearColor(0.35, 0.55, 1.0, 1.0))
entry_comp.set_attenuation_radius(550.0)

# 4. Interactive Light Switch near the starting area
switch_cls = unreal.load_class(None, "/Script/TacticalStealth.StealthLightSwitch")
light_switch = actor_sub.spawn_actor_from_class(switch_cls, unreal.Vector(-770, -180, 130), unreal.Rotator(0, 0, 0))
light_switch.set_actor_label("StealthLightSwitch_Main")
light_switch.set_editor_property("LinkedLights", [spot_center, spot_east, spot_north])

# 5. PlayerStart in the dark entry alcove
player_start = actor_sub.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(-980, 0, 100), unreal.Rotator(0, 0, 0))
player_start.set_actor_label("PlayerStart_Entry")

# 6. Patrol Guard with 4 waypoints looping around the pillars
guard_cls = unreal.load_class(None, "/Script/TacticalStealth.StealthGuardCharacter")
guard = actor_sub.spawn_actor_from_class(guard_cls, unreal.Vector(0, -550, 100), unreal.Rotator(0, 90, 0))
guard.set_actor_label("StealthGuard_Patrol")
guard.set_editor_property("PatrolPoints", [
    unreal.Vector(0, -550, 0),
    unreal.Vector(650, -550, 0),
    unreal.Vector(650, 550, 0),
    unreal.Vector(0, 550, 0),
])

# 7. NavMeshBoundsVolume covering the whole room
nav_vol = actor_sub.spawn_actor_from_class(unreal.NavMeshBoundsVolume, unreal.Vector(0, 0, 100), unreal.Rotator(0, 0, 0))
nav_vol.set_actor_label("NavMeshBoundsVolume_Room")
nav_vol.set_actor_scale3d(unreal.Vector(14.0, 11.0, 3.0))

# Save level
level_sub.save_current_level()
unreal.log("SUCCESS: Built and saved /Game/Maps/L_StealthShowcase")
