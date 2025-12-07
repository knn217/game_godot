#pragma once
#include <vector>

#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/array_mesh.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include <godot_cpp/classes/directional_light3d.hpp>

#include "chunk.hpp"

using namespace godot;

struct MeshData {
    std::vector<Vector3> vertices;
    std::vector<Vector3> normals;
    std::vector<Vector2> uvs;
    std::vector<uint32_t> indices;
};

bool is_solid(uint16_t block_id) {
    return true;
}

MeshData mesh_chunk(const Chunk &chunk) {
    MeshData out;

    auto add_face = [&](const Vector3* verts, const Vector3& normal) {
        uint32_t start = out.vertices.size();

        for (int i = 0; i < 4; i++) {
            out.vertices.push_back(verts[i]);
            out.normals.push_back(normal);
            out.uvs.push_back(Vector2((i==0||i==3)?0:1, i<2?0:1));
        }

        out.indices.push_back(start + 0);
        out.indices.push_back(start + 1);
        out.indices.push_back(start + 2);
        out.indices.push_back(start + 2);
        out.indices.push_back(start + 3);
        out.indices.push_back(start + 0);
    };

    // Offsets for cube faces
    const Vector3 FACE_OFFSETS[6][4] = {
        // +X
        { {1,0,0}, {1,1,0}, {1,1,1}, {1,0,1} },
        // -X
        { {0,0,1}, {0,1,1}, {0,1,0}, {0,0,0} },
        // +Y
        { {0,1,1}, {1,1,1}, {1,1,0}, {0,1,0} },
        // -Y
        { {0,0,0}, {1,0,0}, {1,0,1}, {0,0,1} },
        // +Z
        { {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1} },
        // -Z
        { {0,1,0}, {1,1,0}, {1,0,0}, {0,0,0} }
    };

    const Vector3 FACE_NORMALS[6] = {
        {1,0,0}, {-1,0,0}, {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1}
    };

    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int y = 0; y < CHUNK_SIZE; y++) {
            for (int z = 0; z < CHUNK_SIZE; z++) {

                uint16_t id = chunk.get(x,y,z);
                if (!is_solid(id)) continue;

                // For each of 6 faces
                for (int f = 0; f < 6; f++) {
                    int nx = x + (int)FACE_NORMALS[f].x;
                    int ny = y + (int)FACE_NORMALS[f].y;
                    int nz = z + (int)FACE_NORMALS[f].z;

                    bool neighbor_solid = false;

                    if (nx >= 0 && nx < CHUNK_SIZE &&
                        ny >= 0 && ny < CHUNK_SIZE &&
                        nz >= 0 && nz < CHUNK_SIZE) {
                        neighbor_solid = is_solid(chunk.get(nx,ny,nz));
                    }

                    if (!neighbor_solid) {
                        Vector3 verts[4];
                        for (int i = 0; i < 4; i++)
                            verts[i] = Vector3(x, y, z) + FACE_OFFSETS[f][i];
                        add_face(verts, FACE_NORMALS[f]);
                    }
                }
            }
        }
    }

    return out;
}

Ref<ArrayMesh> make_mesh_from_data(
    const PackedVector3Array &vertices,
    const PackedVector3Array &normals,
    const PackedVector2Array &uvs,
    const PackedInt32Array &indices
) {
    Array arrays;
    arrays.resize(Mesh::ARRAY_MAX);
    arrays[Mesh::ARRAY_VERTEX] = vertices;
    arrays[Mesh::ARRAY_NORMAL] = normals;
    arrays[Mesh::ARRAY_TEX_UV] = uvs;
    arrays[Mesh::ARRAY_INDEX] = indices;

    Ref<ArrayMesh> mesh;
    mesh.instantiate();
    mesh->add_surface_from_arrays(Mesh::PRIMITIVE_TRIANGLES, arrays);
    return mesh;
}

Array data_array_square() {
    // --- Create arrays for mesh data ---
    PackedVector3Array vertices;
    PackedVector3Array normals;
    PackedVector2Array uvs;
    PackedInt32Array  indices;

    // Simple example: create a quad (2 triangles)
    vertices.push_back(Vector3(0, 0, 0));
    vertices.push_back(Vector3(1, 0, 0));
    vertices.push_back(Vector3(1, 1, 0));
    vertices.push_back(Vector3(0, 1, 0));

    normals.push_back(Vector3(0, 0, -1));
    normals.push_back(Vector3(0, 0, -1));
    normals.push_back(Vector3(0, 0, -1));
    normals.push_back(Vector3(0, 0, -1));

    // normals.push_back(Vector3(0, 0, 1));
    // normals.push_back(Vector3(0, 0, 1));
    // normals.push_back(Vector3(0, 0, 1));
    // normals.push_back(Vector3(0, 0, 1));

    uvs.push_back(Vector2(0, 0));
    uvs.push_back(Vector2(1, 0));
    uvs.push_back(Vector2(1, 1));
    uvs.push_back(Vector2(0, 1));

    // 2 triangles
    indices.push_back(0);
    indices.push_back(1);
    indices.push_back(2);
    indices.push_back(0);
    indices.push_back(2);
    indices.push_back(3);

    Array arr;
    arr.resize(Mesh::ARRAY_MAX);

    arr[Mesh::ARRAY_VERTEX] = vertices;
    arr[Mesh::ARRAY_NORMAL] = normals;
    arr[Mesh::ARRAY_TEX_UV] = uvs;
    arr[Mesh::ARRAY_INDEX] = indices;

    return arr;
}

Array data_array_cube() {
    PackedVector3Array vertices = {
        // Front
        {-1, -1,  1},
        { 1, -1,  1},
        { 1,  1,  1},
        {-1,  1,  1},
        // Back
        {-1, -1, -1},
        { 1, -1, -1},
        { 1,  1, -1},
        {-1,  1, -1}
    };

    PackedInt32Array indices = {
        // front face
        0,1,2,  0,2,3,
        // back face
        4,6,5,  4,7,6,
        // left
        4,0,3,  4,3,7,
        // right
        1,5,6,  1,6,2,
        // top
        3,2,6,  3,6,7,
        // bottom
        4,5,1,  4,1,0
    };

    PackedVector3Array normals;
    normals.resize(vertices.size());
    for (int i = 0; i < normals.size(); i++) {
        normals[i] = vertices[i].normalized();
    }

    Array arr;
    arr.resize(Mesh::ARRAY_MAX);
    arr[Mesh::ARRAY_VERTEX] = vertices;
    arr[Mesh::ARRAY_INDEX] = indices;
    arr[Mesh::ARRAY_NORMAL] = normals;

    return arr;
}

void make_chunk(Node3D *parent, bool unlit = true) {
    // --- 1. Create mesh instance ---
    MeshInstance3D *mi = memnew(MeshInstance3D);

    // --- 3. Create ArrayMesh ---
    Ref<ArrayMesh> mesh;
    mesh.instantiate();

    Array arr = data_array_cube(); // Create mesh data
    mesh->add_surface_from_arrays(Mesh::PRIMITIVE_TRIANGLES, arr);

    // --- 4. Assign mesh to MeshInstance ---
    mi->set_mesh(mesh);

    // --- 5. Add to scene ---
    parent->add_child(mi);
    mi->set_position(Vector3(0,0,-1));
    mi->set_name("custom_mesh");

    if (unlit) {
        Ref<StandardMaterial3D> mat;
        mat.instantiate();
        mat->set_shading_mode(StandardMaterial3D::SHADING_MODE_UNSHADED);
        mat->set_albedo(Color(1,0,0)); // red quad
        mat->set_cull_mode(BaseMaterial3D::CULL_DISABLED);

        mi->set_surface_override_material(0, mat);
    }
    else {
        auto light = memnew(DirectionalLight3D);
        parent->add_child(light);
    }
}
