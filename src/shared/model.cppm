module;

#include <assimp/scene.h>

#include <QtCore/QString>
#include <QtOpenGL/QOpenGLFunctions_3_3_Core>
#include <QtOpenGL/QOpenGLShaderProgram>
#include <QtOpenGL/QOpenGLTexture>

#include <memory>
#include <vector>

export module model;

import mesh;

export class Model
{
public:
    Model(QOpenGLFunctions_3_3_Core *funcs, const QString &path);
    void draw(QOpenGLShaderProgram &shaderProgram);

private:
    // model data
    QOpenGLFunctions_3_3_Core *m_funcs {nullptr};
    std::vector<Texture> textures_loaded;
    std::vector<Mesh> meshes;
    std::vector<std::unique_ptr<QOpenGLTexture>> m_ownedTextures;
    QString directory;

    void loadModel(const QString &path);
    void processNode(aiNode *node, const aiScene *scene);
    Mesh processMesh(aiMesh *mesh, const aiScene *scene);
    std::vector<Texture> loadMaterialTextures(aiMaterial *mat, aiTextureType type,
                                              const QString &typeName);
    unsigned int textureFromFile(const QString &path);
};
